#include "helper/utils.h"
#include <cassert>
#include <cstdlib>
#include <format>
#include <iostream>
#include <utility>

auto extractValue(const std::string &line) -> int {
  if (line.size() < 2U) {
    return 0;
  }
  const auto key = line[0];
  const auto value = std::stoi(line.substr(1U));
  return key == 'L' ? -value : value;
}

auto step(auto current_value, auto value, const auto max_value)
    -> std::pair<int, unsigned> {
  auto zero_count = 0U;

  auto [q, r] = std::pair{value / max_value, value % max_value};
  const auto new_value = current_value + r;
  zero_count += std::abs(q);
  if ((new_value <= 0 || new_value >= max_value) && r != 0 &&
      current_value != 0) {
    zero_count++;
  }
  current_value = (new_value + max_value) % max_value;

  return {current_value, zero_count};
}

auto calulateFinalValue(const auto &content, const auto initial_value,
                        const auto max_value) {
  auto current_value = initial_value;
  auto zero_hits = 0U;
  for (const auto &line : content) {
    auto delta = extractValue(line);
    auto [new_value, zero_count] = step(current_value, delta, max_value);

    current_value = new_value;
    zero_hits += zero_count;
  }

  return zero_hits;
}

int main() {
  helper::print_day(1);
  const auto sample_content = helper::read_lines("day_01/sample.txt");

  const auto content = helper::read_lines("day_01/input.txt");
  const auto initial_value = 50;
  const auto max_value = 100;

  const auto sample_final_value =
      calulateFinalValue(sample_content, initial_value, max_value);
  assert(sample_final_value == 6);
  const auto final_value =
      calulateFinalValue(content, initial_value, max_value);
  std::cout << std::format("Final value: {} \n", final_value);

  return 0;
}
