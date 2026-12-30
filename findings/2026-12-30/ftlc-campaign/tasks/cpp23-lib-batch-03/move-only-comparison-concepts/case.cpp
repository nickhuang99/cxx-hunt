// P2404R3 move-only types support for comparison concepts
#include <concepts>
#include <compare>
#include <cstdio>
struct M {
  int v;
  explicit M(int x): v(x) {}
  M(const M&) = delete;
  M& operator=(const M&) = delete;
  M(M&&) = default;
  M& operator=(M&&) = default;
  bool operator==(const M&) const = default;
  auto operator<=>(const M&) const = default;
};
static_assert(std::equality_comparable<M>);
static_assert(std::totally_ordered<M>);
static_assert(std::three_way_comparable<M>);
struct OnlyEq { int v; bool operator==(const OnlyEq&) const = default; };
static_assert(std::equality_comparable<OnlyEq>);
static_assert(!std::totally_ordered<OnlyEq>);
int main(){ printf("concepts_ok=%d\n", 1); return 0; }
