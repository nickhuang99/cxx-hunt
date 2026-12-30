// cpp23-lib-batch-17 / swap(std::move_only_function) (P0288R9 [func.wrap.move.over] utility/functional/move only function/swap2)
#include <functional>
#include <concepts>
#include <cstdio>
using F = std::move_only_function<int(int) const>;
int main() {
  F f = [](int x) { return x + 1; };
  F g = [](int x) { return x * 100; };
  static_assert(noexcept(swap(f, g)));
  static_assert(std::is_nothrow_swappable_v<F>);
  swap(f, g);             // ADL hidden friend
  int r1 = f(2), r2 = g(2);
  std::ranges::swap(f, g);
  int r3 = f(2), r4 = g(2);
  F empty;
  swap(f, empty);
  std::printf("%d %d %d %d empty=%d f_empty=%d\n", r1, r2, r3, r4, (int)!empty, (int)!f);
}
