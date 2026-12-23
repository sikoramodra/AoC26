#include <algorithm>
#include <cstddef>
#include <iostream>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace {

constexpr char TREE = '#';

[[nodiscard]] constexpr bool is_tree(std::span<const std::string_view> area,
                                     std::size_t row,
                                     std::size_t col) noexcept {
  return row < area.size() && col < area[row].size() && area[row][col] == TREE;
}

[[nodiscard]] constexpr std::size_t
count_squares(std::span<const std::string_view> area) noexcept {
  std::size_t total = 0;

  for (const auto row : std::views::iota(std::size_t{0}, area.size())) {
    for (const auto col : std::views::iota(std::size_t{0}, area[row].size())) {
      if (!is_tree(area, row, col)) {
        continue;
      }

      const auto max_side = std::min(area.size() - row, area[row].size() - col);
      total += static_cast<std::size_t>(std::ranges::count_if(
          std::views::iota(std::size_t{1}, max_side), [&](std::size_t side) {
            return is_tree(area, row, col + side) &&
                   is_tree(area, row + side, col) &&
                   is_tree(area, row + side, col + side);
          }));
    }
  }

  return total;
}

} // namespace

int main() {
  std::vector<std::string> rows;
  for (auto &line : std::views::istream<std::string>(std::cin)) {
    rows.push_back(std::move(line));
  }

  const std::vector<std::string_view> area{rows.begin(), rows.end()};
  std::cout << count_squares(area) << '\n';
}
