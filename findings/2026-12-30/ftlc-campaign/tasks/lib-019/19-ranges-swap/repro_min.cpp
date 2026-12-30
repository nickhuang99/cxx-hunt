#include <ranges>
#include <cstdio>
namespace N {
  struct IntLike { int v; };
  void swap(IntLike& lhs, int& rhs) { int t = lhs.v; lhs.v = rhs; rhs = t; }
  void swap(int& lhs, IntLike& rhs) { swap(rhs, lhs); }
}
int main() {
  N::IntLike g1[3]{{1}, {2}, {3}};
  int g2[3]{4, 5, 6};
  std::ranges::swap(g1, g2);       // [range.swap] heterogeneous array swap, p0896r4 example
  std::printf("%d %d %d\n", g1[0].v, g1[2].v, g2[0]);
}
