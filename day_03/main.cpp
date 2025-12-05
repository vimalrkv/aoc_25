#include "helper/utils.h"
#include <cassert>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

std::tuple<std::size_t, std::size_t>
findLargestToRight(const std::vector<std::size_t> &line, const auto start_index,
                   const auto end_index) {
  auto max_value = 0U;
  auto max_index = start_index;
  for (auto i = start_index; i <= end_index; ++i) {
    const auto value = line[i];
    if (value > max_value) {
      max_value = value;
      max_index = i;
      if (max_value == 9U) {
        return {max_value, max_index};
      }
    }
  }
  return {max_value, max_index};
}

auto findLargestNPair(std::vector<std::size_t> line, const std::size_t n) {
  auto result = 0ULL;
  auto [largest, largest_index] = findLargestToRight(line, 0U, line.size() - n);
  result = largest;

  for (auto i = n - 1U; i > 0U; --i) {
    std::tie(largest, largest_index) =
        findLargestToRight(line, largest_index + 1U, line.size() - i);
    result = result * 10U + largest;
  }
  return result;
}

auto PartA(const std::vector<std::string> &lines, const std::size_t n = 2U) {
  auto total = 0ULL;
  for (const auto &line : lines) {
    std::vector<std::size_t> digits;
    for (const auto &ch : line) {
      digits.push_back(static_cast<std::size_t>(ch - '0'));
    }
    const auto result = findLargestNPair(digits, n);
    total += result;
  }
  return total;
}

int main() {
  helper::print_day(3);
  const auto sample_content = helper::read_lines("day_03/sample.txt");
  const auto content = helper::read_lines("day_03/input.txt");
  const auto sample_result = PartA(sample_content);
  std::cout << "Sample Part A: " << sample_result << '\n';
  assert(sample_result == 357U);
  const auto result = PartA(content);
  std::cout << "Part A: " << result << '\n';
  const auto sample_result_b = PartA(sample_content, 12U);
  std::cout << "Sample Part B: " << sample_result_b << '\n';
  assert(sample_result_b == 3121910778619ULL);
  const auto result_b = PartA(content, 12U);
  std::cout << "Part B: " << result_b << '\n';

  return 0;
}
