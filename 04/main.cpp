#include <cstddef>
#include <iostream>
#include <ranges>
#include <string>
#include <unordered_map>
#include <vector>

constexpr auto PART = 2;

namespace {
bool seq_cmp(const std::vector<std::string> &v) {
  std::unordered_map<std::size_t, char> char_of;

  for (std::size_t i = 0; i < v[0].size(); ++i) {
    char_of[i] = '?';
    for (const auto &str : v) {
      if (str[i] == '?') {
        continue;
      }

      if (char_of[i] != '?' && char_of[i] != str[i]) {
        return true;
      }

      char_of[i] = str[i];
    }
  }

  return false;
}

std::size_t instructions_cost(const std::string &str) {
  for (std::size_t step = 1; step < str.length(); ++step) {
    std::vector<std::string> seq;
    for (std::size_t i = 0; i < str.length(); i += step) {
      std::string sub = str.substr(i, step);
      sub.append(step - sub.length(), '?');
      seq.push_back(std::move(sub));
    }

    if (!seq_cmp(seq)) {
      return step;
    }
  }

  return str.length();
}

} // namespace

int main() {
  if constexpr (PART == 1) {
    std::size_t total = 0;
    for (const auto &line : std::views::istream<std::string>(std::cin)) {
      total += instructions_cost(line);
    }

    std::cout << total << '\n';
  }
  if constexpr (PART == 2) {
    std::string input{std::istreambuf_iterator<char>{std::cin},
                      std::istreambuf_iterator<char>{}};

    input.erase(std::remove_if(input.begin(), input.end(),
                               [](auto c) { return std::isspace(c); }),
                input.end());

    std::cout << instructions_cost(input) << '\n';
  }

  return 0;
}
