// P2897R7 std::aligned_accessor — an mdspan accessor expressing pointer over-alignment (C++26)
#include <mdspan>
#include <cstdio>
int main() {
  alignas(64) int buf[4] = {1, 2, 3, 4};
  using A = std::aligned_accessor<int, 64>;
  static_assert(A::byte_alignment == 64);
  std::mdspan<int, std::dims<1>, std::layout_right, A> m(buf, 4);
  std::printf("%d %d %d\n", m[2], (int)A::byte_alignment, (int)(m.data_handle() == buf));
}
