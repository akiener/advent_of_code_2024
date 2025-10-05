#include <map>
#include <sstream>

#include "util.h"
#include "lib/flux.hpp"

int d01p1(const std::vector<std::string>& input) {
  std::vector<int> left;
  std::vector<int> right;

  flux::ref(input)
      .for_each([&](std::string const& line) {
        std::istringstream ls(line);
        int a, b;
        ls >> a >> b;

        left.emplace_back(a);
        right.emplace_back(b);
      });

  flux::sort(left);
  flux::sort(right);

  auto differences = flux::zip(flux::ref(left), flux::ref(right))
                     .map([](auto pair) {
                       return std::abs(pair.first - pair.second);
                     })
                     .sum();

  return differences;
}

int d01p2(const std::vector<std::string>& input) {
  std::vector<int> left;
  std::vector<int> right;

  flux::ref(input)
      .for_each([&](std::string const& line) {
        std::istringstream ls(line);
        int a, b;
        ls >> a >> b;

        left.emplace_back(a);
        right.emplace_back(b);
      });

  auto rightValueToCount = flux::ref(right).fold([](auto acc, auto it) {
    if (acc.contains(it)) {
      acc[it] += 1;
    } else {
      acc.emplace(it, 1);
    }

    return acc;
  }, std::map<int, int>{});

  const auto sum = flux::ref(left)
                   .map([&](auto it) {
                     if (!rightValueToCount.contains(it)) {
                       return 0;
                     }

                     return it * rightValueToCount[it];
                   }).sum();

  return sum;
}

int main() {
  constexpr bool runTest = false;

  const std::vector<std::string> input = [&]() {
    if (runTest) {
      return readTestInput(R"(3   4
4   3
2   5
1   3
3   9
3   3)");
    }

    return readFile("input/01");
  }();

  std::cout << d01p1(input) << std::endl;
  std::cout << d01p2(input) << std::endl;

  return 0;
}