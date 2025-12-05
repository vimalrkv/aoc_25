#include "helper/utils.h"
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <source_location>
#include <utility>
#include <vector>

constexpr std::array<std::array<int, 2U>, 8U> directions{{{{-1, -1}},
                                                          {{-1, 0}},
                                                          {{-1, 1}},
                                                          {{0, -1}},
                                                          {{0, 1}},
                                                          {{1, -1}},
                                                          {{1, 0}},
                                                          {{1, 1}}}};

class Solution {

public:
  Solution(const std::vector<std::vector<char>> &grid) : grid_(grid) {}

  std::size_t solve() {
    std::size_t valid_positions_count = 0U;
    for (std::size_t row = 0U; row < grid_.size(); ++row) {
      for (std::size_t col = 0U; col < grid_[row].size(); ++col) {
        current_position_ = {row, col};
        if (isValidChar()) {
          valid_positions_count++;
          valid_positions_.emplace_back(row, col);
        }
      }
    }
    return valid_positions_count;
  }

  void fillValidPositions() {
    for (const auto &[row, col] : valid_positions_) {
      grid_[row][col] = '.';
    }
  }

private:
  bool isValidPosition(const std::size_t row, const std::size_t col) const {
    return row < grid_.size() && col < grid_[row].size();
  }

  std::array<char, 8U> getAdjacentChars() const {
    std::array<char, 8U> adjacent_chars{};
    const auto [row, col] = current_position_;
    for (std::size_t i = 0U; i < directions.size(); ++i) {
      const auto [d_row, d_col] = directions[i];
      const auto new_row = static_cast<std::size_t>(row) + d_row;
      const auto new_col = static_cast<std::size_t>(col) + d_col;
      if (isValidPosition(new_row, new_col)) {
        adjacent_chars[i] = grid_[new_row][new_col];
      } else {
        adjacent_chars[i] = ' ';
      }
    }
    return adjacent_chars;
  }

  std::size_t countAdjacentAts() const {
    const auto adjacent_Ats = getAdjacentChars();
    return std::count(adjacent_Ats.begin(), adjacent_Ats.end(), '@');
  }

  bool isValidChar() const {
    const auto ch = grid_[current_position_.first][current_position_.second];
    if (ch == '.') {
      return false;
    }
    const auto at_counts = countAdjacentAts();
    return at_counts < 4U;
  }
  std::vector<std::vector<char>> grid_;
  std::pair<std::size_t, std::size_t> current_position_{0U, 0U};
  std::vector<std::pair<std::size_t, std::size_t>> valid_positions_;
};

auto partB(Solution &solution) {
  auto result = solution.solve();
  solution.fillValidPositions();
  while (true) {
    const auto new_result = solution.solve();
    if (new_result == 0U) {
      break;
    }
    result += new_result;
    solution.fillValidPositions();
  }
  return result;
}

int main() {
  helper::print_day(4);

  const auto sample_content = helper::read_char_grid("day_04/sample.txt");
  const auto content = helper::read_char_grid("day_04/input.txt");
  Solution sample_solution(sample_content);

  const auto sample_result = sample_solution.solve();
  std::cout << "Sample Part A: " << sample_result << '\n';
  assert(sample_result == 13U);
  Solution solution(content);
  const auto result = solution.solve();
  std::cout << "Part A: " << result << '\n';

  Solution sample_solution_b(sample_content);
  const auto sample_result_b = partB(sample_solution_b);
  std::cout << "Sample Part B: " << sample_result_b << '\n';
  assert(sample_result_b == 43U);

  Solution solution_b(content);
  const auto result_b = partB(solution_b);
  std::cout << "Part B: " << result_b << '\n';

  return 0;
}
