#pragma once

#include <chrono>
#include <string>

namespace helper {

class ScopedTimer {
public:
  explicit ScopedTimer(std::string label);
  ~ScopedTimer();

  ScopedTimer(const ScopedTimer &) = delete;
  ScopedTimer &operator=(const ScopedTimer &) = delete;

private:
  std::string label_;
  std::chrono::steady_clock::time_point start_;
};

} // namespace helper
