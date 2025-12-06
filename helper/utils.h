#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace helper {

std::string make_day_label(int day);

void print_day(int day);

std::vector<std::string> read_lines(const std::filesystem::path &path);

std::vector<std::vector<char>>
read_char_grid(const std::filesystem::path &path);

void printGrid(const std::vector<std::vector<char>> &grid);

std::vector<std::string> split_string(const std::string &str, char delimiter);

} // namespace helper
