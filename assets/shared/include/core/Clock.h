#pragma once

// Frame timer copied into every generated project.
//
// Tick() returns seconds since the previous Tick(). The value is clamped so a
// long pause (a breakpoint, a dragged window) does not hand the next update a
// huge delta and send gameplay flying.

#include <algorithm>
#include <chrono>

namespace core {

class Clock {
public:
  Clock() : last_(std::chrono::steady_clock::now()) {}

  float Tick() {
    const auto now = std::chrono::steady_clock::now();
    const float seconds = std::chrono::duration<float>(now - last_).count();
    last_ = now;
    return std::min(seconds, 0.25f);
  }

private:
  std::chrono::steady_clock::time_point last_;
};

}  // namespace core
