#include <mdspan>
#include <cstddef>
int main() {
  using E = std::extents<std::size_t, 3, 4>;
  std::layout_left_padded<16>::mapping<E> m(E{});
  return (int)m.stride(1);
}
