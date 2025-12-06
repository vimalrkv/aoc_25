#include "helper/utils.h"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

auto doArithmeticOperation(const std::string &op, const std::size_t a,
                           const std::size_t b) {
  if (op == "+") {
    return a + b;
  } else if (op == "*") {
    return a * b;
  }
  throw std::runtime_error("Unknown operation: " + op);
}

auto removeConsecutiveSpaces(std::string str) {
  const auto new_end =
      std::unique(str.begin(), str.end(), [](char lhs, char rhs) {
        return (lhs == ' ') && (rhs == ' ');
      });
  str.erase(new_end, str.end());
  return str;
}

class Solution {
  struct Window {
    std::size_t start;
    std::size_t end;
  };

public:
  Solution(const std::vector<std::string> &lines) : lines_{lines} {}

  std::size_t solve() {
    assignData();
    auto result = std::size_t{};
    for (auto column = 0U; column < data_[0].size(); ++column) {
      const auto op = data_.back()[column];
      auto column_result = std::stoull(data_[0][column]);
      for (auto row = 1U; row < data_.size() - 1; ++row) {
        const auto value = std::stoull(data_[row][column]);
        column_result = doArithmeticOperation(op, column_result, value);
      }

      result += column_result;
    }
    return result;
  }

  void assignData() {
    for (auto line : lines_) {
      line = removeConsecutiveSpaces(line);
      auto result = helper::split_string(line, ' ');
      result.erase(
          std::remove_if(result.begin(), result.end(),
                         [](const std::string &s) { return s.empty(); }),
          result.end());
      data_.emplace_back(std::move(result));
    }
  }

  void linesToGrid() {
    const auto max_rows = lines_.size();
    const auto max_columns = lines_[0].size();
    grid_.resize(max_columns, std::string(max_rows, ' '));

    for (std::size_t r = 0; r < max_rows; ++r) {
      for (std::size_t c = 0; c < max_columns; ++c) {
        grid_[c][r] = lines_[r][c];
      }
    }
  }

  void printGrid() const {
    for (auto line : grid_) {
      for (const auto ch : line) {
        std::cout << ch;
      }
      std::cout << '\n';
    }
  }

  auto solvePartB() {
    linesToGrid();
    auto op = std::string{};
    std::vector<std::size_t> values;
    auto result = std::size_t{};

    for (auto &line : grid_) {
      const auto all_of_spaces = std::all_of(
          line.begin(), line.end(), [](const char ch) { return ch == ' '; });
      if (line.back() != ' ') {
        op = line.back();
      }
      if (all_of_spaces) {

        result += std::accumulate(values.begin() + 1, values.end(), values[0U],
                                  [op](const auto acc, const auto val) {
                                    return doArithmeticOperation(op, acc, val);
                                  });

        values.clear();
        continue;
      }

      const auto value = std::stoull(line);

      values.push_back(value);
    }
    result += std::accumulate(values.begin() + 1, values.end(), values[0U],
                              [op](const auto acc, const auto val) {
                                return doArithmeticOperation(op, acc, val);
                              });

    return result;
  }

private:
  std::vector<std::vector<std::string>> data_;
  std::vector<std::string> lines_;
  std::vector<std::string> grid_;
};

int main() {
  helper::print_day(6);

  const auto sample_content = helper::read_lines("day_06/sample.txt");
  const auto input_content = helper::read_lines("day_06/input.txt");
  Solution sample_solution(sample_content);

  const auto sample_result = sample_solution.solve();
  std::cout << "Sample Part A: " << sample_result << '\n';
  assert(sample_result == 4277556U);

  const auto sample_result_b = sample_solution.solvePartB();
  std::cout << "Sample Part B: " << sample_result_b << '\n';
  assert(sample_result_b == 3263827U);

  Solution solution(input_content);

  const auto result = solution.solve();
  std::cout << "Part A: " << result << '\n';
  const auto result_b = solution.solvePartB();
  std::cout << "Part B: " << result_b << '\n';

  return 0;
}
