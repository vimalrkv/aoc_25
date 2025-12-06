#include "helper/utils.h"

#include "helper/timer.h"

#include <filesystem>
#include <format>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace helper {

std::string make_day_label(int day) {
  std::ostringstream oss;
  oss << "Day " << std::setw(2) << std::setfill('0') << day;
  return oss.str();
}

namespace {
ScopedTimer &day_timer(const int day) {
  static ScopedTimer timer(make_day_label(day));
  return timer;
}

const char *color_for_char(char ch) {
  switch (ch) {
  case '@':
    return "\x1b[95m";
  case '.':
    return "\x1b[91m";
  case '#':
    return "\x1b[96m";
  case '*':
    return "\x1b[91m";
  default:
    return "";
  }
}
} // namespace

void print_day(int day) {
  (void)day_timer(day);
  std::cout << make_day_label(day) << std::endl;
}

std::vector<std::string> read_lines(const std::filesystem::path &path) {
  std::ifstream input(path);
  if (!input.is_open()) {
    throw std::runtime_error(
        std::format("Failed to open file: {}", path.string()));
  }

  std::vector<std::string> lines;
  for (std::string line; std::getline(input, line);) {
    lines.push_back(std::move(line));
  }

  if (!input.eof() && input.fail()) {
    throw std::runtime_error(
        std::format("Error while reading file: {}", path.string()));
  }

  return lines;
}

std::vector<std::vector<char>>
read_char_grid(const std::filesystem::path &path) {
  const auto lines = read_lines(path);
  std::vector<std::vector<char>> grid;
  for (const auto &line : lines) {
    grid.emplace_back(line.begin(), line.end());
  }
  return grid;
}

void printGrid(const std::vector<std::vector<char>> &grid) {
  constexpr auto reset = "\x1b[0m";

  for (const auto &row : grid) {
    std::cout << "| ";
    for (const auto &ch : row) {
      const auto *color = color_for_char(ch);
      if (color[0] != '\0') {
        std::cout << color << ch << reset << " |";
      } else {
        std::cout << ch << " |";
      }
    }
    std::cout << '\n';
  }
}

std::vector<std::string> split_string(const std::string &str, char delimiter) {
  std::vector<std::string> result;
  std::stringstream ss(str);
  std::string item;

  while (std::getline(ss, item, delimiter)) {
    result.push_back(item);
  }

  return result;
}

} // namespace helper
