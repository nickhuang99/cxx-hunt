#include <ranges>
#include <concepts>
#include <cstdio>
namespace N {
  struct IntLike {
    int v;
    friend void swap(IntLike& a, IntLike& b) noexcept { int t = a.v; a.v = b.v; b.v = t; }
    friend void swap(IntLike& a, int& b) noexcept { int t = a.v; a.v = b; b = t; }
    friend void swap(int& a, IntLike& b) noexcept { swap(b, a); }
  };
}
int main() {
  int a[3] = {1, 2, 3}, b[3] = {4, 5, 6};
  std::ranges::swap(a, b);
  printf("%d %d %d %d\n", a[0], a[2], b[0], b[2]);
  N::IntLike g1[3]{{1}, {2}, {3}};
  int g2[3] = {4, 5, 6};
  std::ranges::swap(g1, g2);  // heterogeneous array swap
  printf("%d %d %d %d\n", g1[0].v, g1[2].v, g2[0], g2[2]);
  int h1 = 27, h2 = 28;
  std::ranges::swap(h1, h2);
  printf("%d %d\n", h1, h2);
  static_assert(std::swappable<int>);
  static_assert(std::swappable_with<int&, int&>);
  static_assert(std::swappable<N::IntLike>);
}
