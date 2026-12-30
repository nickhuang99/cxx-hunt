#include <mdspan>
#include <cstddef>
#include <cstdio>
// P2642R6: padded mdspan layouts (layout_left_padded / layout_right_padded)
int main() {
  using E = std::extents<size_t, 3, 4>;
  std::layout_left_padded<16>::mapping<E> m(E{});
  std::layout_right_padded<8>::mapping<E> r(E{});
  printf("%zu %zu %zu %zu\n", (size_t)m.stride(0), (size_t)m.stride(1), (size_t)r.stride(0), (size_t)r.stride(1));
  int buf[128]{};
  std::mdspan<int, E, std::layout_left_padded<16>> md(buf, E{});
  md[2, 3] = 9;
  printf("%d %d\n", md[2, 3], md[0, 1]);
  printf("%zu\n", (size_t)m.required_span_size());
  return 0;
}
