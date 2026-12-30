// P0185R1 — (nothrow-)swappable traits
// ISO: [meta.unary.prop] is_swappable / is_nothrow_swappable / *_with; cppreference utility/swap.html, type_traits.html
#include <type_traits>
#include <utility>
#include <cstdio>
struct NoSwap { NoSwap() = default; NoSwap(const NoSwap&) = delete; NoSwap& operator=(const NoSwap&) = delete; };
struct AdlSwap { int v; };
void swap(AdlSwap& a, AdlSwap& b) noexcept { int t = a.v; a.v = b.v; b.v = t; }
struct ThrowingSwap { int v; };
void swap(ThrowingSwap& a, ThrowingSwap& b) noexcept(false) { int t = a.v; a.v = b.v; b.v = t; }
int main(){
  static_assert(std::is_swappable<int>::value, "");
  static_assert(std::is_nothrow_swappable<int>::value, "");
  static_assert(std::is_swappable_v<AdlSwap>, "");
  static_assert(std::is_nothrow_swappable<AdlSwap>::value, "");
  static_assert(std::is_swappable<ThrowingSwap>::value, "");
  static_assert(!std::is_nothrow_swappable<ThrowingSwap>::value, "");
  static_assert(!std::is_swappable<NoSwap>::value, "");
  static_assert(std::is_swappable_with<int&, int&>::value, "");
  static_assert(!std::is_swappable_with<int&, long&>::value, "");
  static_assert(std::is_nothrow_swappable_with<int&, int&>::value, "");
  AdlSwap a{1}, b{2};
  using std::swap; swap(a, b);
  std::printf("ans=%d %d %d %d\n", (int)std::is_swappable<int>::value,
              (int)std::is_nothrow_swappable<ThrowingSwap>::value, a.v, b.v);
  return 0;
}
