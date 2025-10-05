#include "day02.h"

#include <charconv>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

#include "../vendor/flux.hpp"

using namespace std::literals;

std::vector<std::vector<int>> parseReports(
    const std::vector<std::string>& input) {
  return flux::ref(input)
         .map([](const std::string_view& s) {
           return flux::split(s, ' ')
                  .filter([](auto token) {
                    return !flux::is_empty(token);
                  })

                  .filter_map(
                      [](auto token) -> std::optional<int> {
                        int value = 0;
                        const char* begin = flux::data(token);
                        const char* end =
                            begin + flux::size(token);
                        auto [ptr, ec] = std::from_chars(
                            begin, end, value);
                        if (ec == std::errc{} && ptr == end)
                          return value;

                        return std::nullopt;
                      })
                  .to<std::vector<int>>();
         })
         .to<std::vector<std::vector<int>>>();
}

auto isSafe = [](auto const& it) -> bool {
  auto zipped = flux::zip(flux::ref(it), flux::ref(it).drop(1));

  auto isMonotonicallyIncreasing = zipped.all([](auto const& pair) {
    return pair.first < pair.second;
  });

  auto isMonotonicallyDecreasing = zipped.all([](auto const& pair) {
    return pair.first > pair.second;
  });

  if (isMonotonicallyIncreasing == isMonotonicallyDecreasing) {
    return false;
  }

  if (!zipped.all([](auto const& pair) {
    auto diff = std::abs(pair.first - pair.second);
    return 1 <= diff and diff <= 3;
  })) {
    return false;
  }

  return true;
};

int d02p1(const std::vector<std::string>& input) {
  const auto reports = parseReports(input);

  auto const count = flux::ref(reports)
      .count_if(isSafe);

  return static_cast<int>(count);
}

int d02p2(const std::vector<std::string>& input) {
  const auto reports = parseReports(input);

  const auto count = flux::ref(reports)
      .count_if([](std::vector<int> const& report) {
        auto omit_at = [&](const size_t i) {
          auto left = flux::ref(report).take(i);
          auto right = flux::ref(report).drop(i + 1);
          return flux::chain(left, right);
        };

        auto dampenedReports = flux::iota(std::size_t{0}, report.size())
            .map(omit_at);

        return dampenedReports.any([](auto const& it) {
          return isSafe(it);
        });
      });

  return static_cast<int>(count);
}