#include <type_traits>
#include <cstdio>
constexpr int f(int n) {
  if (std::is_constant_evaluated()) return n * 2;
  return n + 100;
}
constexpr int a = f(5);
static_assert(f(5) == 10);
int main() {
  int b = f(5);
  printf("%d %d %d\n", a, b, (int)std::is_constant_evaluated());
  auto g = []() constexpr { if (std::is_constant_evaluated()) return 1; else return 2; };
  static_assert(g() == 1);
  printf("%d\n", g());
}
