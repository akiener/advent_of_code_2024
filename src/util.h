#ifndef ADVENT_OF_CODE_2024_UTIL_H
#define ADVENT_OF_CODE_2024_UTIL_H

#include <fstream>
#include <iostream>
#include <vector>

#include "../vendor/flux.hpp"

[[nodiscard]]
inline std::vector<std::string> readFile(std::string const& fileName) {
  std::ifstream file(fileName);
  if (!file.is_open()) {
    throw std::runtime_error("cannot open file");
  }

  std::vector<std::string> lines;
  std::string line;
  while (std::getline(file, line)) {
    lines.push_back(line);
  }

  return lines;
}

[[nodiscard]]
inline std::vector<std::string> readTestInput(std::string const& testInput) {
  const std::vector<std::string> input = flux::ref(testInput)
                                         .split('\n')
                                         .map([](auto it) {
                                           return std::string(
                                               flux::to<std::string>(it));
                                         })
                                         .to<std::vector>();

  return input;
}

#endif //ADVENT_OF_CODE_2024_UTIL_H