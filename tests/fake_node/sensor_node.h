// Stands in for the shared sensor_node.h: settings, a battery, one file, and no radio.
#pragma once
#include <map>
#include <vector>

#include "Arduino.h"
#include "config.h"
#include "sensor_link.h"

void prepareSensor();
void measure(sensorlink::Report& report, float chipC);
bool reportNow();
void reported(bool delivered);
void beforeRestart();

extern uint16_t fakeBatteryMv;
inline uint16_t readBatteryMv() { return fakeBatteryMv; }
// Settings as they were changed by the test, or else the first ones from config.h
extern std::map<uint8_t, int32_t> fakeSettings;
inline int32_t setting(uint8_t code) {
  if (fakeSettings.count(code)) return fakeSettings[code];
  for (const sensorlink::Item& i : PRODUCT_SETTINGS) if (i.code == code) return i.value;
  return 0;
}
extern std::vector<uint8_t> fakeFile;
extern int fakeWrites;
inline bool readFile(const char*, void* data, size_t size) {
  if (fakeFile.size() != size) return false;
  memcpy(data, fakeFile.data(), size);
  return true;
}
inline bool writeFile(const char*, const void* data, size_t size) {
  const uint8_t* bytes = static_cast<const uint8_t*>(data);
  fakeFile.assign(bytes, bytes + size);
  fakeWrites++;
  return true;
}
inline void beginNode() { prepareSensor(); }
inline void runNode() {}
