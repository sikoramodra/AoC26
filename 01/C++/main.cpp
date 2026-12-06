#include <algorithm>
#include <cstddef>
#include <functional>
#include <iostream>
#include <ranges>
#include <unordered_map>

namespace {

using Entry = std::pair<int, int>; // {count, item}

template <std::strict_weak_order<Entry, Entry> Better = std::ranges::greater>
[[nodiscard]] int solve(const std::unordered_map<int, int> &counts,
                        std::size_t n, Better better = {}) {
  std::vector<Entry> bestN(std::min(n, counts.size()));

  auto entries = counts | std::views::transform([](const auto &kv) {
                   return Entry{kv.second, kv.first};
                 });

  std::ranges::partial_sort_copy(entries, bestN, better);

  return std::ranges::fold_left(
      bestN, std::int64_t{1},
      [](std::int64_t acc, const Entry &e) { return acc * e.second; });
}

} // namespace

int main() {
  constexpr std::size_t N = 3;
  std::unordered_map<int, int> counts;

  for (int value : std::views::istream<int>(std::cin)) {
    ++counts[value];
  }

  std::cout << solve(counts, N) << '\n';
  std::cout << solve(counts, N, std::ranges::less{}) << '\n';

  return 0;
}
