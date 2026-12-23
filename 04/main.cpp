#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <ranges>
#include <string>
#include <string_view>

namespace {

enum class Part : std::uint8_t { One, Two };
constexpr Part PART = Part::Two;

constexpr char UNKNOWN = '?';

[[nodiscard]] constexpr bool is_valid_period(std::string_view barcode,
                                             std::size_t period) noexcept {
  for (std::size_t start = 0; start < period; ++start) {
    char color = UNKNOWN;
    for (std::size_t i = start; i < barcode.size(); i += period) {
      if (barcode[i] == UNKNOWN) {
        continue;
      }
      if (color == UNKNOWN) {
        color = barcode[i];
      } else if (color != barcode[i]) {
        return false;
      }
    }
  }
  return true;
}

[[nodiscard]] constexpr std::size_t
instructions_cost(const std::string_view &barcode) noexcept {
  const auto periods = std::views::iota(std::size_t{1}, barcode.size() + 1);
  const auto best = std::ranges::find_if(periods, [barcode](std::size_t p) {
    return is_valid_period(barcode, p);
  });
  return best == periods.end() ? 0 : *best;
}

} // namespace

int main() {
  if constexpr (PART == Part::One) {
    auto costs = std::views::istream<std::string>(std::cin) |
                 std::views::transform(instructions_cost);

    std::cout << std::ranges::fold_left(costs, std::size_t{0}, std::plus{})
              << '\n';
  } else if constexpr (PART == Part::Two) {
    std::string barcode = std::views::istream<std::string>(std::cin) |
                          std::views::join | std::ranges::to<std::string>();

    std::cout << instructions_cost(barcode) << '\n';
  }

  return 0;
}
