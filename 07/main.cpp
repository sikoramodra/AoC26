#include <charconv>
#include <cstdlib>
#include <expected>
#include <iostream>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <system_error>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <variant>
#include <vector>

namespace {

enum class Part : std::uint8_t { One, Two };
constexpr Part PART = Part::One;

struct Point {
  int x;
  int y;

  friend constexpr Point operator+(Point a, Point b) noexcept {
    return {a.x + b.x, a.y + b.y};
  }
};

struct Absolute {
  Point at;
};
struct Offset {
  Point delta;
  std::string from;
};
struct Between {
  std::string first;
  std::string second;
};

using Statement = std::variant<Absolute, Offset, Between>;
using Parsed = std::pair<std::string, Statement>;

template <typename... Ts> struct Overloaded : Ts... {
  using Ts::operator()...;
};

[[nodiscard]] std::optional<int> parse_int(std::string_view s) {
  if (s.starts_with('+')) {
    s.remove_prefix(1);
  }
  int value{};
  const auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), value);
  if (ec != std::errc{} || ptr != s.data() + s.size()) {
    return std::nullopt;
  }
  return value;
}

[[nodiscard]] std::optional<Point> parse_point(std::string_view s) {
  const auto comma = s.find(',');
  if (comma == std::string_view::npos) {
    return std::nullopt;
  }
  const auto x = parse_int(s.substr(0, comma));
  const auto y = parse_int(s.substr(comma + 1));
  if (!x || !y) {
    return std::nullopt;
  }
  return Point{*x, *y};
}

[[nodiscard]] std::optional<Parsed> parse_line(std::string_view line) {
  const auto tokens =
      line | std::views::split(' ') |
      std::views::transform([](auto &&t) { return std::string_view(t); }) |
      std::ranges::to<std::vector>();

  if (tokens.size() < 4 || tokens[1] != "is") {
    return std::nullopt;
  }
  std::string name{tokens[0]};

  if (tokens.size() == 4 && tokens[2] == "at") {
    if (const auto p = parse_point(tokens[3])) {
      return Parsed{std::move(name), Absolute{*p}};
    }
  } else if (tokens.size() == 5 && tokens[3] == "from") {
    if (const auto p = parse_point(tokens[2])) {
      return Parsed{std::move(name), Offset{*p, std::string{tokens[4]}}};
    }
  } else if (tokens.size() == 6 && tokens[2] == "between" &&
             tokens[4] == "and") {
    return Parsed{std::move(name),
                  Between{std::string{tokens[3]}, std::string{tokens[5]}}};
  }
  return std::nullopt;
}

using Result = std::expected<Point, std::string>;

class Resolver {
public:
  explicit Resolver(
      const std::unordered_map<std::string, Statement> &statements)
      : statements_{statements} {}

  [[nodiscard]] Result resolve(const std::string &name) {
    if (const auto it = known_.find(name); it != known_.end()) {
      return it->second;
    }

    const auto it = statements_.find(name);
    if (it == statements_.end()) {
      return std::unexpected{"unknown location " + name};
    }
    if (!in_progress_.insert(name).second) {
      return std::unexpected{"circular definition at " + name};
    }

    const Result result = std::visit(
        Overloaded{[](const Absolute &s) -> Result { return s.at; },
                   [this](const Offset &s) -> Result {
                     const auto base = resolve(s.from);
                     if (!base) {
                       return base; // forward the error
                     }
                     return *base + s.delta;
                   },
                   [this](const Between &s) -> Result {
                     const auto a = resolve(s.first);
                     if (!a) {
                       return a;
                     }
                     const auto b = resolve(s.second);
                     if (!b) {
                       return b;
                     }
                     return Point{(a->x + b->x) / 2, (a->y + b->y) / 2};
                   }},
        it->second);

    in_progress_.erase(name);
    if (result) {
      known_.emplace(name, *result);
    }
    return result;
  }

private:
  const std::unordered_map<std::string, Statement> &statements_;
  std::unordered_map<std::string, Point> known_;
  std::unordered_set<std::string> in_progress_;
};

[[nodiscard]] constexpr std::string_view seek_target(Part part) noexcept {
  switch (part) {
  case Part::One:
    return "SHOVEL";
  case Part::Two:
    return "X";
  }
  std::unreachable();
}

} // namespace

constexpr std::string_view SEEK = seek_target(PART);

int main() {
  std::unordered_map<std::string, Statement> statements;

  std::string line;
  while (std::getline(std::cin, line)) {
    auto parsed = parse_line(line);
    if (!parsed) {
      std::cerr << "cannot parse \"" << line << "\"\n";
      return EXIT_FAILURE;
    }
    statements.insert_or_assign(std::move(parsed->first),
                                std::move(parsed->second));
  }

  Resolver resolver{statements};
  const auto shovel = resolver.resolve(std::string{SEEK});
  if (!shovel) {
    std::cerr << shovel.error() << '\n';
    return EXIT_FAILURE;
  }

  std::cout << shovel->x << ',' << shovel->y << '\n';
}
