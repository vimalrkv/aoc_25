#include "helper/utils.h"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <optional>

struct Ranges {
  std::size_t start;
  std::size_t end;

  bool operator<(const Ranges &other) const { return start < other.start; }
};

struct Result {
  bool found;
  std::size_t index;
};

class Solution {
public:
  Solution(const std::vector<std::string> &lines) {
    for (const auto &line : lines) {
      if (line.empty()) {
        continue;
      }
      const auto pos = line.find('-');
      if (pos == std::string::npos) {
        values_.push_back(std::stoull(line));
        continue;
      }
      ranges_.push_back(Ranges{std::stoull(line.substr(0, pos)),
                               std::stoull(line.substr(pos + 1))});
    }
    std::sort(ranges_.begin(), ranges_.end());
    mergeRanges();
  }

  std::size_t solve() {
    std::ranges::sort(values_);
    auto range_count = 0ULL;
    auto start_index = 0U;
    for (const auto &value : values_) {
      const auto result = checkIfInRange(value, start_index);
      if (result.has_value() && result->found) {
        range_count++;
        start_index = result->index;
      }
    }
    return range_count;
  }

  std::size_t solvePartB() {
    auto total_count =
        std::accumulate(merged_ranges_.begin(), merged_ranges_.end(), 0ULL,
                        [](const auto acc, const auto &range) {
                          return acc + (range.end - range.start + 1U);
                        });

    return total_count;
  }

private:
  void mergeRanges() {
    if (ranges_.empty()) {
      return;
    }
    merged_ranges_.push_back(ranges_[0]);
    for (std::size_t i = 1U; i < ranges_.size(); ++i) {
      auto &last_range = merged_ranges_.back();
      const auto &current_range = ranges_[i];
      if (current_range.start <= last_range.end + 1U) {
        last_range.end = std::max(last_range.end, current_range.end);
      } else {
        merged_ranges_.push_back(current_range);
      }
    }
  }

  std::optional<Result> checkIfInRange(const std::size_t value,
                                       const auto start_index) const {
    for (auto i = start_index; i < merged_ranges_.size(); ++i) {
      const auto &range = merged_ranges_[i];
      if (value >= range.start && value <= range.end) {
        return Result{true, i};
      }
      if (value < range.start) {
        return Result{false, i};
      }
    }
    return std::nullopt;
  }

  std::vector<Ranges> ranges_;
  std::vector<Ranges> merged_ranges_;
  std::vector<std::size_t> values_;
};

int main() {
  helper::print_day(5);
  const auto sample_content = helper::read_lines("day_05/sample.txt");
  const auto content = helper::read_lines("day_05/input.txt");
  Solution sample_solution(sample_content);
  const auto sample_result = sample_solution.solve();
  std::cout << "Sample Part A: " << sample_result << '\n';
  assert(sample_result == 3U);
  Solution solution(content);
  const auto result = solution.solve();
  std::cout << "Part A: " << result << '\n';
  const auto sample_part_b = sample_solution.solvePartB();
  std::cout << "Sample Part B: " << sample_part_b << '\n';
  assert(sample_part_b == 14U);
  const auto part_b = solution.solvePartB();
  std::cout << "Part B: " << part_b << '\n';

  return 0;
}
