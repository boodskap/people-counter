// Measures the distance in two views, one beside the other, with a VL53L1X laser distance sensor.
// Uses Pololu's VL53L1X library. One view looks down beside the wall, the other a hand's width farther out.
#pragma once
#include <VL53L1X.h>
#include <Wire.h>

#include "door_count.h"

class DistanceViews {
 public:
  DistanceViews(uint8_t dataPin, uint8_t clockPin) : dataPin_(dataPin), clockPin_(clockPin) {}

  // Sets the sensor up. False if it does not answer.
  bool begin(bool longSideAlongWall) {
    working_ = false;
    end();
    if (!wiresFree()) return false;
    Wire.setPins(dataPin_, clockPin_);
    Wire.begin();
    Wire.setClock(400000);
    busOn_ = true;
    chip_ = VL53L1X();  // forgets what the library knew about the chip before a loose wire or a cut
    chip_.setTimeout(100);
    if (!chip_.init()) return false;
    // Up to 1.3 m, and the least disturbed by sunlight. 20 ms is the shortest that this range allows.
    if (!chip_.setDistanceMode(VL53L1X::Short) || !chip_.setMeasurementTimingBudget(20000)) return false;
    // Half of the 16 x 16 light cells for each view. Middles from the table in ST's manual UM2555.
    if (longSideAlongWall) chip_.setROISize(16, 8);
    else chip_.setROISize(8, 16);
    middles_[0] = longSideAlongWall ? 195 : 167;
    middles_[1] = longSideAlongWall ? 60 : 231;
    return working_ = true;
  }

  // Measures one view, 0 or 1, and lets other tasks run meanwhile. About 23 ms.
  // Returns false if the sensor does not answer.
  bool look(uint8_t view, uint16_t& mm) {
    if (!working_) return false;
    chip_.setROICenter(middles_[view]);
    chip_.readSingle(false);
    if (chip_.last_status != 0) return working_ = false;
    delay(20);
    for (uint8_t tries = 0; !chip_.dataReady() || chip_.last_status != 0; tries++) {
      if (tries >= 40) return working_ = false;
      delay(1);
    }
    const uint16_t distance = chip_.read(false);
    if (chip_.last_status != 0) return working_ = false;
    const VL53L1X::RangeStatus status = chip_.ranging_data.range_status;
    const bool good = status == VL53L1X::RangeValid || status == VL53L1X::RangeValidMinRangeClipped;
    mm = good ? distance : door::kNothing;
    return true;
  }

  // Lets go of the wires. The chip sleeps by itself between measurements.
  void end() {
    if (busOn_) Wire.end();
    busOn_ = working_ = false;
  }

 private:
  // With a wire pulled LOW, the Wire library would wait for ever and nothing would be counted.
  bool wiresFree() const {
    pinMode(dataPin_, INPUT_PULLUP);
    pinMode(clockPin_, INPUT_PULLUP);
    delay(1);
    // A chip that was cut off in the middle of an answer lets go after nine clock pulses.
    for (uint8_t i = 0; i < 9 && digitalRead(dataPin_) == LOW; i++) {
      pinMode(clockPin_, OUTPUT);
      digitalWrite(clockPin_, LOW);
      delayMicroseconds(10);
      pinMode(clockPin_, INPUT_PULLUP);
      delayMicroseconds(10);
    }
    const bool free = digitalRead(dataPin_) == HIGH && digitalRead(clockPin_) == HIGH;
    pinMode(dataPin_, INPUT);
    pinMode(clockPin_, INPUT);
    return free;
  }

  const uint8_t dataPin_, clockPin_;
  uint8_t middles_[2] = {195, 60};
  bool busOn_ = false, working_ = false;
  VL53L1X chip_;
};
