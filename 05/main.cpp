#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <limits>
#include <span>
#include <utility>
#include <vector>

namespace {

enum class Part : std::uint8_t { One, Two };
constexpr Part PART = Part::Two;

using Value = std::uint32_t;

enum class Kind : std::uint8_t {
  Append,
  Multiply,
  Divide,
  Replace,
  Octal,
  Backspace
};

struct Button {
  Kind kind;
  Value a = 0;
  Value b = 0;
};

[[nodiscard]] constexpr Value replace_digit(Value v, Button button) noexcept {
  if (v == 0) {
    return button.a == 0 ? button.b : 0;
  }

  Value result = 0;
  Value place = 1;
  for (; v > 0; v /= 10, place *= 10) {
    const Value digit = v % 10;
    result += (digit == button.a ? button.b : digit) * place;
  }
  return result;
}

[[nodiscard]] constexpr Value to_octal(Value v) noexcept {
  Value result = 0;
  Value place = 1;
  for (; v > 0; v /= 8, place *= 10) {
    result += (v % 8) * place;
  }
  return result;
}

[[nodiscard]] constexpr Value apply(Button button, Value v) noexcept {
  switch (button.kind) {
  case Kind::Append:
    return v * 10 + button.a;
  case Kind::Multiply:
    return v * button.a;
  case Kind::Divide:
    return v / button.a;
  case Kind::Replace:
    return replace_digit(v, button);
  case Kind::Octal:
    return to_octal(v);
  case Kind::Backspace:
    return v / 10;
  }
  std::unreachable();
}

[[nodiscard]] constexpr Value press(Button button, Value v,
                                    Value max_value) noexcept {
  const Value result = apply(button, v);
  return result > max_value ? v : result;
}

constexpr Value UNLIMITED = std::numeric_limits<Value>::max();

[[maybe_unused]] [[nodiscard]] constexpr Value
sum_within(std::span<const Button> buttons, std::size_t presses) {
  std::vector<Value> reached{0};

  for (std::size_t i = 0; i < presses; ++i) {
    const auto known = reached.size();
    for (std::size_t j = 0; j < known; ++j) {
      for (const Button button : buttons) {
        reached.push_back(press(button, reached[j], UNLIMITED));
      }
    }
    std::ranges::sort(reached);
    reached.erase(std::ranges::unique(reached).begin(), reached.end());
  }

  return std::ranges::fold_left(reached, Value{0}, std::plus{});
}

[[maybe_unused]] [[nodiscard]] Value
sum_all_reachable(std::span<const Button> buttons, Value max_value) {
  std::vector<bool> seen(max_value + 1);
  std::vector<Value> pending{0};
  seen[0] = true;

  Value sum = 0;
  while (!pending.empty()) {
    const Value v = pending.back();
    pending.pop_back();
    sum += v;

    for (const Button button : buttons) {
      const Value next = press(button, v, max_value);
      if (!seen[next]) {
        seen[next] = true;
        pending.push_back(next);
      }
    }
  }

  return sum;
}

} // namespace

constexpr std::array PUZZLE{
    Button{Kind::Append, 6},    Button{Kind::Multiply, 8},
    Button{Kind::Append, 9},    Button{Kind::Octal},
    Button{Kind::Backspace},    Button{Kind::Multiply, 9},
    Button{Kind::Divide, 3},    Button{Kind::Replace, 0, 5},
    Button{Kind::Replace, 1, 9}};

constexpr Value MAX_DISPLAY = 9999;

int main() {
  if constexpr (PART == Part::One) {
    std::cout << sum_within(PUZZLE, 3) << '\n';
  } else if constexpr (PART == Part::Two) {
    std::cout << sum_all_reachable(PUZZLE, MAX_DISPLAY) << '\n';
  }
}
