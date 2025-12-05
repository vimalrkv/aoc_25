#include "helper/timer.h"

#include <chrono>
#include <iostream>
#include <utility>

namespace helper {

ScopedTimer::ScopedTimer(std::string label)
    : label_(std::move(label)), start_(std::chrono::steady_clock::now()) {}

ScopedTimer::~ScopedTimer() {
    const auto end = std::chrono::steady_clock::now();
    const auto duration_ms =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - start_)
            .count();
    std::cerr << "[timer] " << label_ << " ran for " << duration_ms << " ms"
              << std::endl;
}

}  // namespace helper
