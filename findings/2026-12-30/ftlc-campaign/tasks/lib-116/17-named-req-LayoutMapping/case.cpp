#include <mdspan>
#include <cstdio>
int main(){ using L = std::layout_right::mapping<std::dextents<int,2>>;
  L m(std::dextents<int,2>(2,3));
  std::printf("%zu %zu %d\n", m.extents().extent(0), m.extents().extent(1), (int)m(1,2)); }
