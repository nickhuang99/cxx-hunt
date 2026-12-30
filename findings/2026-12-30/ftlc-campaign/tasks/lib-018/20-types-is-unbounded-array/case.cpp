#include <ranges>
#include <vector>
#include <list>
#include <string>
#include <cstdio>
#include <type_traits>
#include <concepts>
#include <iterator>

static_assert(std::is_unbounded_array_v<int[]>);
static_assert(std::is_unbounded_array_v<const volatile int[]>);
static_assert(std::is_unbounded_array_v<int[][4]>);   // unknown bound outer
static_assert(!std::is_unbounded_array_v<int[3]>);
static_assert(!std::is_unbounded_array_v<int[3][4]>);
static_assert(!std::is_unbounded_array_v<int>);
static_assert(!std::is_unbounded_array_v<int*>);
static_assert(!std::is_unbounded_array_v<int(&)[]>);
static_assert(!std::is_unbounded_array_v<void>);
static_assert(!std::is_unbounded_array_v<std::is_unbounded_array<int[]>>);
static_assert(std::is_unbounded_array<int[]>::value);
static_assert(std::is_unbounded_array_v<double[]>);
int main() {
  std::printf("%d%d%d%d%d%d\n",
              (int)std::is_unbounded_array_v<int[]>, (int)std::is_unbounded_array_v<const int[]>,
              (int)std::is_unbounded_array_v<int[3]>, (int)std::is_unbounded_array_v<int*>,
              (int)std::is_unbounded_array_v<int(&)[]>, (int)std::is_unbounded_array_v<int[][2]>);
  typedef int open[];
  open a = {1, 2, 3};
  open& ra = a;
  std::printf("%d %d %d %d %zu\n",
              (int)std::is_unbounded_array_v<open>, (int)std::is_unbounded_array_v<decltype(a)>,
              (int)std::is_unbounded_array_v<decltype(ra)>, (int)std::is_unbounded_array_v<int[3][4]>, sizeof(a));
  // generic dispatch: unbounded array vs bounded array vs pointer via the trait
  auto kind = [](auto v) { return v ? 2 : 1; };
  std::printf("%d %d %d\n", kind(std::is_unbounded_array_v<int[]>),
              kind(std::is_unbounded_array_v<int[3]>), kind(std::is_unbounded_array_v<int*>));
}
