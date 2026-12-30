#include <iterator>
#include <concepts>
#include <type_traits>
#include <cstdio>
#include <cstddef>
#include <vector>
#include <list>
#include <forward_list>
#include <string>
#include <algorithm>
#include <ranges>
#include <utility>
// ranges::iter_move: CPO yielding an rvalue reference (or prvalue) from an iterator.
#include <memory>
struct ProxIt {
  using value_type = int; using difference_type = std::ptrdiff_t;
  int* p = nullptr;
  int operator*() const { return *p; }
  friend int&& iter_move(const ProxIt& i) noexcept { return static_cast<int&&>(*i.p); }
  ProxIt& operator++() { ++p; return *this; }
  ProxIt operator++(int) { auto t = *this; ++p; return t; }
};
struct NoDeref {
  struct Tag {};
  friend int&& iter_move(const NoDeref&) noexcept { static int x; return static_cast<int&&>(x); }
  friend Tag& operator*(NoDeref&);   // * returns Tag& (non-int) — iter_move still via ADL
};
struct MoveOnly {
  int v;
  MoveOnly(int x) : v(x) {}
  MoveOnly(const MoveOnly&) = delete; MoveOnly& operator=(const MoveOnly&) = delete;
  MoveOnly(MoveOnly&&) = default; MoveOnly& operator=(MoveOnly&&) = default;
};
template<class T> constexpr bool can_imove = requires(T t) { std::ranges::iter_move(t); };
int main(){
  int a[3] = {1,2,3};
  int* p = a;
  static_assert(std::is_same_v<decltype(std::ranges::iter_move(p)), int&&>);
  static_assert(std::is_same_v<decltype(std::ranges::iter_move(std::move_iterator<int*>(p))), int&&>);
  ProxIt px{a};
  static_assert(std::is_same_v<decltype(std::ranges::iter_move(px)), int&&>);
  MoveOnly mv[2] = {MoveOnly(1), MoveOnly(2)};
  MoveOnly* mp = mv;
  MoveOnly taken = std::ranges::iter_move(mp);
  int&& r = std::ranges::iter_move(ProxIt{a});
  std::printf("p=%d mv=%d prox=%d adl_no_deref=%d no_deref=%d\n",
    (int)std::is_same_v<decltype(std::ranges::iter_move(p)), int&&>,
    (int)std::is_same_v<decltype(std::ranges::iter_move(mp)), MoveOnly&&>,
    (int)std::is_same_v<decltype(std::ranges::iter_move(px)), int&&>,
    (int)can_imove<NoDeref>, (int)can_imove<int>);
  (void)r; (void)taken;
  std::printf("moved=%d\n", taken.v);
  return 0;
}
