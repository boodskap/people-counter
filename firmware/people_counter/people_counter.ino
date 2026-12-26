// People counter: Seeed XIAO nRF52840 + Wio-SX1262 + a VL53L1X distance sensor above a door. It looks
// down in two views, one behind the other, and tells from their order who goes in and who goes out.
// It measures distances only: no picture, no sound, and nothing that tells one person from another.
//
// Counting has a task of its own, so nobody is missed while the radio is busy. Radio, LoRaWAN and
// settings are in sensor_node.h, which every sensor product shares.
#include "distance_views.h"
#include "door_count.h"
#include "sensor_node.h"

constexpr uint8_t PIN_CLOCK = D6, PIN_DATA = D7;
// Joined to GND when the unit hangs outside the room, or when in and out come out the wrong way round
constexpr uint8_t PIN_OTHER_WAY = D0;
constexpr const char* COUNTS_FILE = "/people";
// Not more often, to spare the flash. A restart by itself is rare.
constexpr uint32_t SAVE_EVERY_MS = 2UL * 3600 * 1000;

// What the counting task has found, for the reports
struct News {
  door::Counts counts;
  bool counting;  // false while it rests to spare the battery
  bool fault;     // no answer from the sensor, or something sits in front of it
  bool mainsOn;
};
News news = {};

// What the receiver knows. A change is reported at once.
struct Told {
  bool crowded, fault, mainsOn;
};

struct SavedCounts {
  door::Counts counts;
  uint32_t check;
};

News latest() {
  taskENTER_CRITICAL();
  const News copy = news;
  taskEXIT_CRITICAL();
  return copy;
}

// ---------- The counting task ----------

DistanceViews views(PIN_DATA, PIN_CLOCK);
door::Zone zones[2];
door::Walker walker;
door::Tally tally;
door::Lasting mains(3000), silent(10000), blocked(10000);
volatile uint32_t quietMs = 240UL * 60000;    // set by the main task, as is the next one
volatile bool batteryEnough = true;
bool viewsReady = false;
uint32_t triedAt = 0;

bool chargerGives5V() { return NRF_POWER->USBREGSTATUS & POWER_USBREGSTATUS_VBUSDETECT_Msk; }

// The pull-up is only on for the moment of looking, so the link uses no current.
bool otherWay() {
  pinMode(PIN_OTHER_WAY, INPUT_PULLUP);
  delay(1);
  const bool linked = digitalRead(PIN_OTHER_WAY) == LOW;
  pinMode(PIN_OTHER_WAY, INPUT);
  return linked;
}

void countPeople(uint32_t now) {
  uint16_t mm[2] = {door::kNothing, door::kNothing};
  bool answered = viewsReady;
  for (uint8_t i = 0; i < 2 && answered; i++) answered = views.look(i, mm[i]);
  viewsReady = answered;
  silent.look(!answered, now);
  if (!answered) {
    walker = door::Walker();
    if (now - triedAt < 2000) return;
    triedAt = now;
    viewsReady = views.begin(CHIP_LONG_SIDE_ALONG_WALL);
    return;
  }
  const bool atWall = zones[0].look(mm[0], now), farther = zones[1].look(mm[1], now);
  blocked.look(zones[0].blocked() || zones[1].blocked(), now);
  if (zones[0].learnt() || zones[1].learnt()) walker.spoil();
  if (atWall || farther) tally.somebody(now);
  const door::Pass pass = walker.look(atWall, farther);
  if (pass == door::Pass::kNone) return;
  // Inside the room, somebody who comes in walks away from the wall that the unit hangs on.
  if ((pass == door::Pass::kAway) != otherWay()) tally.enter(now);
  else tally.leave(now);
}

// One round: both views, about 46 ms.
void countingRound() {
  const uint32_t now = millis();
  const bool mainsOn = mains.look(chargerGives5V(), now);
  const bool counting = mainsOn || batteryEnough;
  if (counting) {
    countPeople(now);
  } else {
    if (viewsReady) views.end();
    viewsReady = false;
  }
  tally.look(now, quietMs);
  const News found = {tally.counts(), counting, counting && (silent.state() || blocked.state()), mainsOn};
  taskENTER_CRITICAL();
  news = found;
  taskEXIT_CRITICAL();
}

void countingTask(void*) {
  while (true) {
    countingRound();
    delay(viewsReady ? 1 : 200);
  }
}

// ---------- The counts, kept through a restart ----------

uint32_t savedAt = 0;
door::Counts savedCounts = {0, 0, 0};

uint32_t checkOf(const door::Counts& c) { return ~(c.in * 31 + c.out * 17 + static_cast<uint32_t>(c.inside)); }

void saveCounts() {
  const door::Counts c = latest().counts;
  if (c.in == savedCounts.in && c.out == savedCounts.out && c.inside == savedCounts.inside) return;
  const SavedCounts saved = {c, checkOf(c)};
  if (!writeFile(COUNTS_FILE, &saved, sizeof(saved))) return;
  savedCounts = c;
  savedAt = millis();
}

void loadCounts() {
  SavedCounts saved;
  if (readFile(COUNTS_FILE, &saved, sizeof(saved)) && saved.check == checkOf(saved.counts)) savedCounts = saved.counts;
  tally.start(savedCounts, millis());
  news.counts = savedCounts;
}

// ---------- What sensor_node.h asks for ----------

door::Crowd crowd;
door::Lasting mainsTold(60000);  // a flicker of the power is not worth a report
Told told = {false, false, false}, inReport = {false, false, false};

Told worthTelling() {
  const News n = latest();
  return {n.counting && crowd.look(n.counts.inside, setting(sensorlink::kMostInside)), n.fault, mainsTold.look(n.mainsOn, millis())};
}

void prepareSensor() { pinMode(PIN_OTHER_WAY, INPUT); }

// Asked every two seconds while the main task sleeps.
bool reportNow() {
  quietMs = setting(sensorlink::kQuietMinutes) * 60000UL;
  const uint16_t batteryMv = readBatteryMv();
  if (batteryMv < BATTERY_COUNT_MV) batteryEnough = false;
  if (batteryMv > BATTERY_COUNT_MV + 100) batteryEnough = true;
  const Told is = worthTelling();
  return is.crowded != told.crowded || is.fault != told.fault || is.mainsOn != told.mainsOn;
}

void measure(sensorlink::Report& report, float) {
  const News n = latest();
  inReport = worthTelling();
  if (n.counting) {
    report.values.add(sensorlink::kInside, n.counts.inside);
    report.values.add(sensorlink::kPeopleIn, n.counts.in);
    report.values.add(sensorlink::kPeopleOut, n.counts.out);
    report.values.add(sensorlink::kCrowded, inReport.crowded);
  }
  report.values.add(sensorlink::kMainsOn, n.mainsOn);
  report.values.add(sensorlink::kSensorFault, n.fault);
  if (millis() - savedAt >= SAVE_EVERY_MS || report.batteryMv < BATTERY_SAVE_MV) saveCounts();
}

void reported(bool delivered) {
  if (delivered) told = inReport;
}

void beforeRestart() { saveCounts(); }

void setup() {
  beginNode();
  loadCounts();
  xTaskCreate(countingTask, "count", 512, nullptr, TASK_PRIO_NORMAL, nullptr);
}
void loop() { runNode(); }
