// P2389R2 std::dims for std::mdspan — alias dims<Rank, IndexType = size_t> = dextents<IndexType, Rank> (C++26)
#include <mdspan>
#include <type_traits>
#include <cstdio>
int main() {
  int a[6] = {1, 2, 3, 4, 5, 6};
  static_assert(std::is_same_v<std::dims<2>, std::dextents<std::size_t, 2>>);
  static_assert(std::is_same_v<std::dims<2, int>, std::dextents<int, 2>>);
  std::mdspan<int, std::dims<2>> m(a, 2, 6 / 2);
  std::printf("%d %d %d %d\n", (int)m.extent(0), (int)m.extent(1), m[1, 2],
              (int)std::dims<1>::rank());
}
