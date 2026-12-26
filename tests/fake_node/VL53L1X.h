// Stands in for Pololu's VL53L1X library, over a pretend sensor and the people below it.
#pragma once
#include "Wire.h"

class VL53L1X {
 public:
  enum DistanceMode { Short, Medium, Long, Unknown };
  enum RangeStatus : uint8_t { RangeValid = 0, SigmaFail = 1, SignalFail = 2, RangeValidMinRangeClipped = 3, None = 255 };
  struct RangingData { uint16_t range_mm; RangeStatus range_status; };
  RangingData ranging_data = {};
  uint8_t last_status = 0;

  void setTimeout(uint16_t) {}
  bool init();
  bool setDistanceMode(DistanceMode mode) { return mode == Short; }
  bool setMeasurementTimingBudget(uint32_t us) { return us >= 20000; }
  void setROISize(uint8_t width, uint8_t height) { width_ = width; height_ = height; }
  void setROICenter(uint8_t spad) { centre_ = spad; }
  uint16_t readSingle(bool blocking);
  bool dataReady();
  uint16_t read(bool blocking);

 private:
  uint8_t centre_ = 0, width_ = 0, height_ = 0;
  uint32_t startedAt_ = 0;
};
