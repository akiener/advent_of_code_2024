#include <format>
#include <map>
#include <sstream>

#include "src/day01.h"
#include "src/day02.h"
#include "src/util.h"
#include "vendor/flux.hpp"

const auto dayFunctions = std::map<
  int, std::pair<std::function<int (std::vector<std::string>)>, std::function<
                   int (std::vector<std::string>)>>>{
    {1, {d01p1, d01p2}},
    {2, {d02p1, d02p2}},
};

int main() {
  constexpr bool runTest = false;
  constexpr int day = 2;

  const std::string dayString = std::format("{:02d}", day);

  const std::vector<std::string> input = [&]() {
    if (runTest) {
      return readFile("input_test/" + dayString);
    }

    return readFile("input/" + dayString);
  }();

  auto [part1, part2] = dayFunctions.at(day);

  std::cout << "day " << dayString << std::endl;
  std::cout << std::endl;
  std::cout << "part 1: " << std::endl;
  std::cout << part1(input) << std::endl;
  std::cout << std::endl;
  std::cout << "part 2: " << std::endl;
  std::cout << part2(input) << std::endl;

  return 0;
}