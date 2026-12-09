#include <iostream>
#include <numeric>
#include <ostream>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {
struct AllowedOperations {
  std::vector<int> op1;
  std::vector<int> op2;
  std::vector<int> op3;
  std::vector<std::pair<int, int>> op4;
};

int op1(int initial_res, int n) { return initial_res * 10 + n; }

int op2(int initial_res, int n) { return initial_res * n; }

int op3(int initial_res, int n) { return initial_res / n; }

int op4(int initial_res, std::pair<char, char> p) {
  if (initial_res == 0) {
    return p.first == 0 ? p.second : 0;
  }

  int result = 0;
  int place = 1;

  for (; initial_res > 0; initial_res /= 10, place *= 10) {
    const int digit = initial_res % 10;
    result += (digit == p.first ? p.second : digit) * place;
  }

  return result;
}

int op5(int initial_res) {
  auto result = 0;
  auto place = 1;
  for (; initial_res > 0; initial_res /= 8, place *= 10) {
    result += (initial_res % 8) * place;
  }
  return result;
}

int op6(int initial_res) { return initial_res / 10; }

void unique_results(std::unordered_set<int> &unique, int rounds,
                    AllowedOperations &ops, int initial_res = 0) {
  if (rounds == 0) {
    unique.insert(initial_res);
    return;
  }

  for (auto v : ops.op1) {
    int res1 = op1(initial_res, v);
    unique.insert(res1);
    unique_results(unique, rounds - 1, ops, res1);
  }

  for (auto v : ops.op2) {
    int res2 = op2(initial_res, v);
    unique.insert(res2);
    unique_results(unique, rounds - 1, ops, res2);
  }

  for (auto v : ops.op3) {
    int res3 = op3(initial_res, v);
    unique.insert(res3);
    unique_results(unique, rounds - 1, ops, res3);
  }

  for (auto v : ops.op4) {
    int res4 = op4(initial_res, v);
    unique.insert(res4);
    unique_results(unique, rounds - 1, ops, res4);
  }

  int res5 = op5(initial_res);
  unique.insert(res5);
  unique_results(unique, rounds - 1, ops, res5);

  int res6 = op6(initial_res);
  unique.insert(res6);
  unique_results(unique, rounds - 1, ops, res6);

  return;
}

} // namespace

int main() {

  std::unordered_set<int> unique;
  AllowedOperations ops({6, 9}, {8, 9}, {3}, {{0, 5}, {1, 9}});
  // AllowedOperations ops({9}, {9}, {2}, {{1, 9}});

  const int rounds = 3;

  unique_results(unique, rounds, ops);
  auto sum = std::accumulate(unique.begin(), unique.end(), 0);

  std::cout << sum << '\n';

  return 0;
}
