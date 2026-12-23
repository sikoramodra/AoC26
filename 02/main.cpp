#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>

namespace {

enum class Part : std::uint8_t { One, Two };
constexpr Part PART = Part::Two;

constexpr std::string_view WAYPOINTS = "roygbv";
constexpr std::size_t SIZE = WAYPOINTS.size();

[[nodiscard]] constexpr std::size_t steps(std::size_t from,
                                          std::size_t to) noexcept {
  return (to + SIZE - from - 1) % SIZE + 1;
}

[[nodiscard]] constexpr std::optional<std::size_t>
travel_distance(std::string_view program) noexcept {
  std::size_t distance = 0;
  std::size_t last = 0;

  for (const char c : program) {
    const auto waypoint = WAYPOINTS.find(c);
    if (waypoint == std::string_view::npos) {
      return std::nullopt;
    }
    distance += steps(last, waypoint);
    last = waypoint;
  }
  return distance;
}

[[nodiscard]] constexpr std::optional<std::size_t>
max_travel_distance(std::string_view program) noexcept {
  std::array<std::size_t, SIZE> counts{};

  for (const char c : program) {
    const auto waypoint = WAYPOINTS.find(c);
    if (waypoint == std::string_view::npos) {
      return std::nullopt;
    }
    ++counts[waypoint];
  }

  std::size_t distance = counts[0] * SIZE;
  std::size_t distinct = 0;
  std::size_t lowest = 0;

  for (std::size_t i = 1; i < SIZE; ++i) {
    if (counts[i] == 0) {
      continue;
    }
    distance += (counts[i] - 1) * SIZE;
    if (distinct++ == 0) {
      lowest = i;
    }
  }

  if (distinct > 0) {
    distance += (distinct - 1) * SIZE + lowest;
  }
  return distance;
}

[[nodiscard]] constexpr std::optional<std::size_t>
get_distance(Part part, std::string_view program) noexcept {
  switch (part) {
  case Part::One:
    return travel_distance(program);
  case Part::Two:
    return max_travel_distance(program);
  }
  std::unreachable();
}

} // namespace

int main() {
  std::string program;
  for (const char c : std::views::istream<char>(std::cin)) {
    program += c;
  }

  const auto distance = get_distance(PART, program);
  if (!distance) {
    std::cerr << "program contains a color other than r, o, y, g, b, v\n";
    return EXIT_FAILURE;
  }

  std::cout << "distance: " << *distance << '\n';
}
