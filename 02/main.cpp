#include <algorithm>
#include <cstddef>
#include <functional>
#include <iostream>
#include <ranges>
#include <unordered_map>
#include <unordered_set>

constexpr auto PART = 2;

namespace {

constexpr std::string_view WAYPOINTS = "roygbv";
constexpr std::size_t SIZE = WAYPOINTS.size();

[[nodiscard]] constexpr std::size_t steps(std::size_t from,
                                          std::size_t to) noexcept {
  return (to + SIZE - from - 1) % SIZE + 1;
}

[[nodiscard]] std::size_t
waypoints_steps(std::unordered_set<char> waypoints) noexcept {
  std::size_t distance = 0;
  std::size_t last = 0;

  if (waypoints.contains(WAYPOINTS.at(0))) {
    distance += SIZE;
    waypoints.erase(WAYPOINTS.at(0));
  }

  while (!waypoints.empty()) {
    const auto next =
        std::ranges::max_element(waypoints, std::less{}, [last](char c) {
          return steps(last, WAYPOINTS.find(c));
        });

    const auto waypoint = WAYPOINTS.find(*next);
    distance += steps(last, waypoint);

    last = waypoint;
    waypoints.erase(next);
  }

  return distance;
}

} // namespace

int main() {
  std::size_t distance = 0;

  if constexpr (PART == 1) {
    std::size_t last = 0;

    for (const auto c : std::views::istream<char>(std::cin)) {
      const auto waypoint = WAYPOINTS.find(c);

      distance += steps(last, waypoint);
      last = waypoint;
    }
  }

  if constexpr (PART == 2) {
    std::unordered_map<char, int> counts;

    for (const auto c : std::views::istream<char>(std::cin)) {
      ++counts[c];
    }

    std::unordered_set<char> waypoints;
    for (const auto &[c, count] : counts) {
      distance += (count - 1) * SIZE;
      waypoints.insert(c);
    }

    distance += waypoints_steps(waypoints);
  }

  std::cout << "distance: " << distance << '\n';

  return 0;
}
