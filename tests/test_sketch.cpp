// Runs the sketch itself above a pretend door with people walking through it: tests/run.sh
// The two views are followed as rays from the sensor down to heads, shoulders and things, so walking
// speed, height and mounting height matter as they would at a real door.
#include <cmath>
#include <cstdio>
#include <cstdlib>

#include "people_counter.ino"

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

uint32_t fakeMs = 0;
uint16_t fakeBatteryMv = 4000;
std::map<uint8_t, int32_t> fakeSettings;
std::vector<uint8_t> fakeFile;
int fakeWrites = 0;
TwoWire Wire;
FakePower fakePower = {1};

// ---------- The door ----------

// Metres. x is the distance from the wall that the unit hangs on; below 0 is inside the doorway, under the wall.
struct Person {
  float height, from, to, speed;  // walks from x to x
  uint32_t startMs;
  bool darkHair;
  float back;                     // turns round there and walks back; 0: no
  float x(uint32_t now) const {
    const float way = speed * (now - startMs) / 1000.0f, sign = to > from ? 1 : -1;
    if (back != 0) {
      const float there = std::fabs(back - from);
      if (way > there) return back - sign * (way - there);
    }
    return from + sign * way;
  }
};
static std::vector<Person> people;
static float mountedAt = 2.2f, lookLeansBy = 12;  // height of the sensor, and its lean away from the wall in degrees
struct Thing { float x0, x1, top; };              // a shelf, a door leaf, a trolley
static std::vector<Thing> things;
static bool connected = true, stuck = false;
static int shortedWire = -1;
static bool link = false;
static uint32_t looks = 0;

// What one view sees: about 13 degrees wide, beside its neighbour
static float seen(bool farView) {
  int count = 0;
  float nearest = 99;
  for (int i = 0; i < 13; i++) {
    const float a = (lookLeansBy + (farView ? 0.5f : -12.5f) + i) * 0.0174533f;
    float hit = mountedAt / std::cos(a);  // the floor
    auto flat = [&](float x0, float x1, float top) {
      const float down = mountedAt - top, x = 0.011f + down * std::tan(a);
      if (down > 0 && x >= x0 && x <= x1 && down / std::cos(a) < hit) hit = down / std::cos(a);
    };
    for (const Thing& t : things) flat(t.x0, t.x1, t.top);
    for (const Person& p : people) {
      const float x = p.x(fakeMs);
      flat(x - 0.12f, x + 0.12f, p.height - 0.28f);  // shoulders
      if (p.darkHair && std::rand() % 3 == 0) continue;
      flat(x - 0.09f, x + 0.09f, p.height - 0.03f);  // head
    }
    if (hit < 1.4f) { count++; if (hit < nearest) nearest = hit; }
  }
  return count >= 2 ? nearest : 99;
}

bool VL53L1X::init() {
  CHECK(Wire.on && Wire.data == D7 && Wire.clock == D6);
  return connected;
}
uint16_t VL53L1X::readSingle(bool blocking) {
  CHECK(!blocking && Wire.on && width_ == 16 && height_ == 8);
  startedAt_ = fakeMs;
  last_status = connected ? 0 : 2;
  looks++;
  return 0;
}
bool VL53L1X::dataReady() { return !stuck && fakeMs - startedAt_ >= 21; }
uint16_t VL53L1X::read(bool) {
  CHECK(centre_ == 195 || centre_ == 60);
  const float mm = seen(centre_ == 60) * 1000;
  ranging_data.range_status = mm > 1350 ? SignalFail : RangeValid;
  ranging_data.range_mm = mm > 1350 ? std::rand() % 1300 : mm + std::rand() % 11 - 5;
  return ranging_data.range_mm;
}

static uint8_t modes[8];
void pinMode(uint8_t pin, uint8_t mode) { modes[pin] = mode; }
int digitalRead(uint8_t pin) {
  if (pin != D0) return pin == shortedWire ? LOW : HIGH;
  CHECK(modes[D0] == INPUT_PULLUP);
  return link ? LOW : HIGH;
}

// ---------- The radio and the two tasks ----------

struct Heard { int inside, in, out, crowded, mains, fault; uint32_t at; };
static std::vector<Heard> heard;
static uint32_t roundAt = 0, stepAt = 0;
static bool listening = true;

static void round() {
  sensorlink::Report r;
  r.batteryMv = fakeBatteryMv;
  measure(r, 25);
  using namespace sensorlink;
  if (listening) heard.push_back({r.values.get(kInside, -1), r.values.get(kPeopleIn, -1), r.values.get(kPeopleOut, -1),
                                  r.values.get(kCrowded, -1), r.values.get(kMainsOn, -1), r.values.get(kSensorFault, -1), fakeMs});
  reported(listening);
  roundAt = millis();
}
static void run(float seconds) {
  const uint32_t start = fakeMs, length = seconds * 1000;
  while (fakeMs - start < length) {
    countingRound();
    delay(viewsReady ? 1 : 200);
    if (fakeMs - stepAt < 2000) continue;
    stepAt = fakeMs;
    if ((reportNow() && millis() - roundAt >= 5000) || millis() - roundAt >= 600000) round();
  }
}
// Long times without anybody go in bigger steps, so that the test does not take all day.
static void idle(float minutes) {
  for (uint32_t s = 0; s < minutes * 60; s += 2) {
    countingRound();
    delay(1950);
    if ((reportNow() && millis() - roundAt >= 5000) || millis() - roundAt >= 600000) round();
  }
}

static void walk(bool in, float speed = 1.2f, float height = 1.65f, bool darkHair = false) {
  people = {{height, in ? -0.8f : 1.5f, in ? 1.5f : -0.8f, speed, fakeMs, darkHair, 0}};
  run(2.3f / speed);
  people.clear();
  run(0.3f);
}
static bool are(uint32_t in, uint32_t out, int32_t inside) {
  const door::Counts c = latest().counts;
  if (c.in == in && c.out == out && c.inside == inside) return true;
  std::printf("  counted in %u out %u inside %d, expected %u %u %d\n", c.in, c.out, c.inside, in, out, inside);
  return false;
}
static void clearCounts() { tally = door::Tally(); tally.start({0, 0, 0}, millis()); run(0.2f); }

static void restart() {
  viewsReady = false;
  views.end();
  zones[0] = zones[1] = door::Zone();
  tally = door::Tally();
  savedCounts = {0, 0, 0};
  news = {};
  setup();
}

int main() {
  fakeMs = 0xFFFFFFFF - 600000;  // the clock starts again from 0 ten minutes into the test
  setup();
  run(5);
  round();
  CHECK(heard.back().inside == 0 && heard.back().fault == 0 && heard.back().mains == 1);

  // In and out, slow and fast, short and tall
  walk(true);
  CHECK(are(1, 0, 1));
  walk(false);
  CHECK(are(1, 1, 0));
  clearCounts();
  uint32_t walks = 0;
  for (float speed : {0.3f, 0.6f, 1.0f, 1.4f, 1.8f}) for (float height : {1.1f, 1.4f, 1.65f, 1.9f}) {
    walk(true, speed, height);
    walks++;
    if (!are(walks, 0, walks)) std::printf("  at %.1f m/s, %.2f m tall\n", speed, height), failures++;
  }
  clearCounts();
  for (int i = 0; i < 200; i++) walk(i % 2 == 0, 0.7f + (std::rand() % 80) / 100.0f, 1.4f + (std::rand() % 50) / 100.0f);
  CHECK(are(100, 100, 0));
  // Other mounting heights
  for (float h : {2.0f, 2.5f}) {
    mountedAt = h;
    clearCounts();
    for (int i = 0; i < 40; i++) walk(i % 2 == 0, 0.8f + (std::rand() % 60) / 100.0f, 1.45f + (std::rand() % 35) / 100.0f);
    CHECK(are(20, 20, 0));
  }
  mountedAt = 2.2f;

  // How well it does with running people and hair that sends little light back. Printed, not promised.
  for (float speed : {2.5f, 3.0f}) {
    clearCounts();
    for (int i = 0; i < 100; i++) walk(true, speed);
    std::printf("running at %.1f m/s: %u in, %u out of 100 in\n", speed, latest().counts.in, latest().counts.out);
    CHECK(latest().counts.out <= 2);
  }
  clearCounts();
  for (int i = 0; i < 100; i++) walk(true, 1.2f, 1.65f, true);
  std::printf("dark hair: %u in, %u out of 100 in\n", latest().counts.in, latest().counts.out);
  CHECK(latest().counts.in >= 95 && latest().counts.out == 0);

  // Somebody behind the other: apart by 0.8 m they are two, closer than an arm's length they may be one
  clearCounts();
  people = {{1.7f, -0.8f, 2.4f, 1.0f, fakeMs, false, 0}, {1.6f, -1.6f, 2.4f, 1.0f, fakeMs, false, 0}};
  run(4);
  people.clear();
  CHECK(are(2, 0, 2));

  // Turns round below the sensor, at every depth: never counted
  clearCounts();
  for (float turn = -0.05f; turn < 0.4f; turn += 0.02f) for (bool in : {true, false}) {
    people = {{1.65f, in ? -0.8f : 1.5f, in ? 1.5f : -0.8f, 1.0f, fakeMs, false, turn}};
    run(4.5f);
    people.clear();
    run(0.3f);
  }
  CHECK(are(0, 0, 0));

  // Stops in the doorway for ten minutes and walks on: not counted, and no fault. Then all is as before.
  things = {{-0.1f, 0.3f, 1.65f}};
  run(600);
  CHECK(!latest().fault);
  things.clear();
  run(10);
  CHECK(are(0, 0, 0));
  walk(true);
  CHECK(are(1, 0, 1));

  // A cupboard 0.9 m high is put below it: after three minutes people are counted above it
  things = {{0.05f, 0.5f, 1.2f}};
  run(200);
  clearCounts();
  walk(true); walk(false); walk(true);
  CHECK(are(2, 1, 1));
  things.clear();
  run(10);
  clearCounts();
  walk(true);
  CHECK(are(1, 0, 1));

  // A cobweb or a poster right in front of the sensor: a fault, until it is gone
  things = {{-0.1f, 0.5f, 2.1f}};
  run(150);
  CHECK(!latest().fault);
  run(60);
  CHECK(latest().fault && heard.back().fault == 1);
  things.clear();
  run(30);
  CHECK(!latest().fault && heard.back().fault == 0);

  // More out than in: never fewer than nobody
  clearCounts();
  walk(false);
  CHECK(are(0, 1, 0));

  // Hung outside the room: the link turns in and out round
  link = true;
  clearCounts();
  walk(false);
  CHECK(are(1, 0, 1));
  link = false;

  // Crowded: told at once, once, and over when it is a tenth fewer
  fakeSettings[sensorlink::kMostInside] = 10;
  clearCounts();
  run(10);
  heard.clear();
  for (int i = 0; i < 10; i++) walk(true);
  run(8);
  for (const Heard& h : heard) CHECK(h.crowded == 0);
  walk(true);
  run(8);
  CHECK(!heard.empty() && heard.back().crowded == 1 && heard.back().inside == 11);
  const size_t before = heard.size();
  walk(false); walk(true); walk(false);
  run(8);
  CHECK(heard.size() == before);  // 10 inside: still crowded, no going to and fro
  walk(false);
  run(8);
  CHECK(heard.back().crowded == 0 && heard.back().inside == 9);
  // Not heard by the receiver: told again
  listening = false;
  walk(true); walk(true);
  run(20);
  listening = true;
  run(8);
  CHECK(heard.back().crowded == 1);
  fakeSettings.clear();
  run(10);

  // A restart keeps the counts; a file that was half written does not
  beforeRestart();
  const door::Counts kept = latest().counts;
  restart();
  CHECK(are(kept.in, kept.out, kept.inside) && kept.inside == 11);
  fakeFile[0] ^= 4;
  restart();
  CHECK(are(0, 0, 0));
  run(5);
  // A busy day writes to the flash at most every two hours
  fakeWrites = 0;
  for (int i = 0; i < 48; i++) { walk(true); idle(30); }
  CHECK(fakeWrites >= 11 && fakeWrites <= 13);

  // Quiet for four hours: the next day starts at nobody
  CHECK(latest().counts.in == 48);
  idle(200);
  CHECK(latest().counts.in == 48);
  idle(15);
  CHECK(are(0, 0, 0));
  fakeSettings[sensorlink::kQuietMinutes] = 20;
  walk(true);
  idle(21);
  CHECK(are(0, 0, 0));
  fakeSettings.clear();
  run(5);

  // The power goes: told after a minute, and it counts on from the battery
  heard.clear();
  fakePower.USBREGSTATUS = 0;
  run(30);
  CHECK(heard.empty());
  walk(true);
  run(60);
  CHECK(heard.back().mains == 0 && heard.back().in == 1);
  // The battery gets low: it stops, leaves the counts out, and gives no false fault
  fakeBatteryMv = 3590;
  run(5);
  looks = 0;
  walk(true);
  run(700);
  CHECK(looks == 0 && heard.back().inside == -1 && heard.back().in == -1 && heard.back().crowded == -1);
  CHECK(heard.back().mains == 0 && heard.back().fault == 0 && !Wire.on);
  fakeBatteryMv = 3650;  // it recovers a little without the load: no going to and fro
  run(20);
  CHECK(looks == 0);
  // The power is back
  fakePower.USBREGSTATUS = 1;
  run(80);
  CHECK(looks > 0 && heard.back().mains == 1);
  walk(true);
  CHECK(are(2, 0, 2));
  fakeBatteryMv = 4000;

  // Loose wires, a short, a chip that hangs: a fault within half a minute, and it recovers
  for (int i = 0; i < 3; i++) {
    heard.clear();
    if (i == 0) connected = false;
    if (i == 1) { shortedWire = D7; connected = false; }
    if (i == 2) stuck = true;
    run(30);
    CHECK(!heard.empty() && heard.back().fault == 1);
    connected = true; shortedWire = -1; stuck = false;
    run(30);
    CHECK(heard.back().fault == 0);
    clearCounts();
    walk(true);
    CHECK(are(1, 0, 1));
  }

  if (failures) return 1;
  std::puts("all sketch checks passed");
}
