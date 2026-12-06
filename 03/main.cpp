#include <cstddef>
#include <iostream>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

namespace {
bool check(std::pair<int, int> pos, std::size_t a,
           const std::vector<std::string> &area) {
  if (pos.first + a >= area.size() ||
      pos.second + a >= area[pos.first].size()) {
    return false;
  }

  return area[pos.first][pos.second + a] == '#' &&
         area[pos.first + a][pos.second] == '#' &&
         area[pos.first + a][pos.second + a] == '#';
}

int count(std::pair<int, int> pos, const std::vector<std::string> &area) {
  int total = 0;

  for (std::size_t j = pos.second + 1; j < area[pos.first].size(); ++j) {
    if (area[pos.first][j] != '#') {
      continue;
    }

    const auto a = j - pos.second;
    if (check(pos, a, area)) {
      ++total;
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

  int total = 0;
  for (std::size_t i = 0; i < rows.size(); ++i) {
    for (std::size_t j = 0; j < rows[i].size(); ++j) {
      if (rows[i][j] == '#') {
        total += count({i, j}, rows);
      }
    }
  }

  std::cout << total << '\n';

  return 0;
}
