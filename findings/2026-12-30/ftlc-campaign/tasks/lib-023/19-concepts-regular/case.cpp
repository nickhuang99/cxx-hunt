#include <concepts>
#include <cstdio>
#include <type_traits>
struct R { int v; bool operator==(const R& o) const { return v == o.v; } bool operator!=(const R& o) const { return v != o.v; } bool operator<(const R& o) const { return v < o.v; } bool operator>(const R& o) const { return v > o.v; } bool operator<=(const R& o) const { return v <= o.v; } bool operator>=(const R& o) const { return v >= o.v; } };
struct PartialEq { int v; bool operator==(const PartialEq& o) const { return v == o.v; } bool operator<(const PartialEq& o) const { return v < o.v; } };
int main(){
  std::printf("regular=%d %d %d\n", (int)std::regular<int>, (int)std::regular<R>, (int)std::regular<PartialEq>);
  std::printf("semi=%d %d\n", (int)std::semiregular<R>, (int)std::semiregular<PartialEq>);
  std::printf("ord=%d %d\n", (int)std::totally_ordered<R>, (int)std::totally_ordered<PartialEq>);
  std::printf("eq=%d %d\n", (int)std::equality_comparable<R>, (int)std::equality_comparable<PartialEq>);
  std::printf("swappable=%d copyable=%d\n", (int)std::swappable<R>, (int)std::copyable<R>);
  static_assert(std::regular<R>);
}
