#include <charconv>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>

namespace {

struct Config {
  std::string seed;
  std::size_t password_start{};
  std::size_t password_length{};
};

[[nodiscard]] std::optional<std::size_t> parse_size(std::string_view s) {
  std::size_t value{};
  const auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), value);
  if (ec != std::errc{} || ptr != s.data() + s.size()) {
    return std::nullopt;
  }
  return value;
}

[[nodiscard]] std::optional<std::string_view>
strip_prefix(std::string_view line, std::string_view prefix) {
  if (!line.starts_with(prefix)) {
    return std::nullopt;
  }
  line.remove_prefix(prefix.size());
  return line;
}

[[nodiscard]] std::optional<Config> parse_input(std::istream &in) {
  Config cfg;
  std::string line;

  auto next_value =
      [&](std::string_view prefix) -> std::optional<std::string_view> {
    if (!std::getline(in, line)) {
      return std::nullopt;
    }
    return strip_prefix(line, prefix);
  };

  const auto seed = next_value("Seed: ");
  if (!seed || seed->empty()) {
    return std::nullopt;
  }
  cfg.seed = *seed;

  const auto start_str = next_value("Password start: ");
  if (!start_str) {
    return std::nullopt;
  }
  const auto start = parse_size(*start_str);
  if (!start) {
    return std::nullopt;
  }
  cfg.password_start = *start;

  const auto length_str = next_value("Password length: ");
  if (!length_str) {
    return std::nullopt;
  }
  const auto length = parse_size(*length_str);
  if (!length) {
    return std::nullopt;
  }
  cfg.password_length = *length;

  return cfg;
}

} // namespace

int main() {
  auto cfg = parse_input(std::cin);
  if (!cfg) {
    std::cerr << "Invalid input\n";
    return EXIT_FAILURE;
  }

  const std::size_t target = cfg->password_start + cfg->password_length;
  auto arr = std::move(cfg->seed);
  arr.reserve(target);

  std::size_t head = 0;
  for (std::size_t step = 1; arr.size() < target; ++step) {
    const auto chunk = std::string_view(arr).substr(head, step);
    for (const char c : chunk | std::views::reverse) {
      if (arr.size() == target) {
        break;
      }
      arr.push_back(c);
    }

    ++head;
  }

  std::cout << arr.substr(cfg->password_start - 1, cfg->password_length)
            << '\n';
}
