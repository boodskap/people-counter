// Turns two distances, measured side by side below the unit, into people who go in and out.
// Plain C++ without Arduino, so that it can be tested on a computer. Times are in milliseconds.
#pragma once
#include <stdint.h>

namespace door {

constexpr uint16_t kNothing = 0xFFFF;    // nothing within reach
constexpr uint16_t kReachMm = 1250;      // farther things don't count: the floor, a low table, most dogs
constexpr uint16_t kTooNearMm = 250;     // a fixed thing this near hides the people behind it
constexpr uint16_t kMarginMm = 150;      // a person has to be this much nearer than a fixed thing
constexpr uint16_t kSameMm = 40;         // a thing that moves less than this is standing still
constexpr uint32_t kFixedAfter = 180000; // still for this long: it is a thing and not a person
constexpr uint32_t kGoneAfter = 5000;    // and away for this long: it was taken away

// One of the two views. Learns what is always there, such as a frame's edge or an open door.
class Zone {
 public:
  // Takes one distance, and says whether somebody is there.
  bool look(uint16_t mm, uint32_t now) {
    if (mm > kReachMm) mm = kNothing;
    learnt_ = learn(mm, now);
    const uint16_t limit = fixed_ == kNothing ? kReachMm : fixed_ > kMarginMm ? fixed_ - kMarginMm : 0;
    if (mm != kNothing && mm <= limit) {
      there_ = true;
      misses_ = 0;
    } else if (there_ && ++misses_ >= 2) {
      // Dark hair sometimes sends no light back, so one miss is not yet a gap.
      there_ = false;
    }
    return there_;
  }
  // The last look changed what it takes for granted.
  bool learnt() const { return learnt_; }
  bool blocked() const { return fixed_ < kTooNearMm; }

 private:
  bool learn(uint16_t mm, uint32_t now) {
    const bool same = started_ && (mm == still_ || (mm != kNothing && still_ != kNothing && mm + kSameMm >= still_ && mm <= still_ + kSameMm));
    if (!same) {
      still_ = mm;
      since_ = now;
      started_ = true;
    }
    if (still_ == fixed_) return false;
    // Farther than before: what was in the way has gone. That is sure much sooner than a new thing.
    const bool farther = still_ == kNothing || (fixed_ != kNothing && still_ > fixed_);
    if (now - since_ < (farther ? kGoneAfter : kFixedAfter)) return false;
    fixed_ = still_;
    return true;
  }

  uint16_t fixed_ = kNothing, still_ = kNothing;
  uint32_t since_ = 0;
  uint8_t misses_ = 0;
  bool there_ = false, started_ = false, learnt_ = false;
};

enum class Pass : int8_t { kNone = 0, kAway = 1, kToWall = -1 };  // away from the wall, or toward it

// Follows somebody through the four steps: one view, both, the other view, none. Each step forward
// counts one and each step back takes one off, so somebody who turns round is not counted.
class Walker {
 public:
  Pass look(bool nearWall, bool farther) {
    // 0 nobody, 1 only at the wall, 2 both, 3 only farther away
    const uint8_t step = nearWall ? (farther ? 2 : 1) : (farther ? 3 : 0);
    if (step == step_) return Pass::kNone;
    if (step_ == 0) {
      place_ = 0;
      jumps_ = 0;
      spoilt_ = sawBoth_ = false;
    }
    const uint8_t moved = (step - step_) & 3;
    if (moved == 1) place_++;
    if (moved == 3) place_--;
    if (moved == 2) {
      if (step_ == 1) place_ += 2;       // from one view to the other
      else if (step_ == 3) place_ -= 2;
      else jumps_++;                     // from nobody to both, or back: a quick walker, or dark hair
    }
    if (step == 2) sawBoth_ = true;
    step_ = step;
    if (step != 0 || spoilt_ || !sawBoth_) return Pass::kNone;
    // With one jump, the other half of the way still tells the direction.
    const int8_t enough = jumps_ == 0 ? 4 : 2;
    if (jumps_ > 1) return Pass::kNone;
    return place_ >= enough ? Pass::kAway : place_ <= -enough ? Pass::kToWall : Pass::kNone;
  }
  // What is there now is not a walker, so don't count it when it goes.
  void spoil() { spoilt_ = true; }

 private:
  uint8_t step_ = 0, jumps_ = 0;
  int8_t place_ = 0;
  bool spoilt_ = false, sawBoth_ = false;
};

struct Counts {
  uint32_t in, out;
  int32_t inside;
};

// The day's counts. Small mistakes add up, so they start again after a long quiet time.
class Tally {
 public:
  void start(const Counts& saved, uint32_t now) {
    counts_ = saved;
    lastAt_ = now;
  }
  void enter(uint32_t now) {
    counts_.in++;
    counts_.inside++;
    lastAt_ = now;
  }
  void leave(uint32_t now) {
    counts_.out++;
    if (counts_.inside > 0) counts_.inside--;  // somebody was missed on the way in
    lastAt_ = now;
  }
  // Somebody is in the doorway, counted or not. That is not a quiet time.
  void somebody(uint32_t now) { lastAt_ = now; }
  void look(uint32_t now, uint32_t quietMs) {
    if (now - lastAt_ < quietMs) return;
    counts_ = {0, 0, 0};
    lastAt_ = now;
  }
  const Counts& counts() const { return counts_; }

 private:
  Counts counts_ = {0, 0, 0};
  uint32_t lastAt_ = 0;
};

// Too many people: from more than `most` on, until it is a tenth fewer, so that it does not flicker.
class Crowd {
 public:
  bool look(int32_t inside, int32_t most) {
    if (inside > most) crowded_ = true;
    if (inside <= most - most / 10) crowded_ = false;
    return crowded_;
  }

 private:
  bool crowded_ = false;
};

// Something that is only true after it has lasted.
class Lasting {
 public:
  explicit Lasting(uint32_t forMs) : for_(forMs) {}
  bool look(bool now, uint32_t ms) {
    if (now == state_) {
      waiting_ = false;
    } else if (!waiting_) {
      waiting_ = true;
      since_ = ms;
    } else if (ms - since_ >= for_) {
      state_ = now;
      waiting_ = false;
    }
    return state_;
  }
  bool state() const { return state_; }

 private:
  const uint32_t for_;
  bool state_ = false, waiting_ = false;
  uint32_t since_ = 0;
};

}  // namespace door
