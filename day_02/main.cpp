#include "helper/utils.h"
#include <cassert>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

auto splitLine(auto line) {
  std::vector<std::string> ids;
  while (!line.empty()) {
    const auto pos = line.find(',');
    if (pos == std::string::npos) {
      ids.push_back(line);
      break;
    } else {
      ids.push_back(line.substr(0, pos));
      line = line.substr(pos + 1);
    }
  }
  return ids;
}

bool isSplitEquals(const std::string &id) {
  const auto len = id.size();
  if (len % 2 != 0) {
    return false;
  }
  const auto mid = len / 2;
  const auto first_half = id.substr(0, mid);
  const auto second_half = id.substr(mid);
  return first_half == second_half;
}
bool isRepeatedPattern(const std::string &s) {
  const auto doubled = s + s;
  const auto n = s.size();
  const auto trimmed = doubled.substr(1, 2 * n - 2);
  return trimmed.find(s) != std::string::npos;
}
auto findMatchingCountsRange(const auto &id,
                             std::function<bool(std::string)> split_func) {
  auto counts = 0ULL;
  const auto split_pos = id.find('-');
  const auto first_id = id.substr(0, split_pos);
  const auto second_id = id.substr(split_pos + 1);

  const auto range_start = std::stoull(first_id);
  const auto range_end = std::stoull(second_id);

  std::cout << "Processing range: " << range_start << " - " << range_end
            << '\n';

  for (auto i = range_start; i <= range_end; ++i) {
    const auto str_i = std::to_string(i);
    if (split_func(str_i)) {
      std::cout << "Matching ID: " << str_i << '\n';
      counts += i;
    }
  }
  return counts;
}

auto findMatchingCounts(
    const auto &ids,
    std::function<bool(std::string)> split_func = isSplitEquals) {
  auto counts = 0ULL;
  for (const auto &id : ids) {
    counts += findMatchingCountsRange(id, split_func);
  }
  return counts;
}

void partA(const auto &ids) {

  const auto counts = findMatchingCounts(ids);
  std::cout << "Part A: " << counts << '\n';
}
void partB(const auto &ids) {
  const auto counts = findMatchingCounts(ids, isRepeatedPattern);
  std::cout << "Part B: " << counts << '\n';
}
void samplePartA(const auto &ids) {
  const auto counts = findMatchingCounts(ids);
  std::cout << "Sample Part A: " << counts << '\n';

  assert(counts == 1227775554ULL);
}
void samplePartB(const auto &ids) {
  const auto counts = findMatchingCounts(ids, isRepeatedPattern);
  assert(4174379265ULL == counts);
  std::cout << "Sample Part B: " << counts << '\n';
}

int main() {
  helper::print_day(2);
  const auto sample_content = helper::read_lines("day_02/sample.txt");
  const auto content = helper::read_lines("day_02/input.txt");

  const auto sample_ids = splitLine(sample_content[0]);
  const auto ids = splitLine(content[0]);
  samplePartA(sample_ids);
  samplePartB(sample_ids);
  partA(ids);
  partB(ids);

  return 0;
}
