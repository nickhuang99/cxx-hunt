#include <mdspan>
#include <cstdio>
int main(){ using L = std::layout_left::mapping<std::dextents<int,2>>;
  L l(std::extents<int,2,3>{});
  std::printf("%d %d\n", (int)l(0,1), (int)l(1,0)); }
