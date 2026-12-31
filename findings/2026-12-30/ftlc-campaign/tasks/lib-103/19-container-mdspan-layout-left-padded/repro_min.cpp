#include <mdspan>
#include <cstdio>
int main(){ using M = std::layout_left_padded<2>::mapping<std::dextents<int,2>>;
  M m(std::dextents<int,2>{3,4}, 2);
  printf("%d %d\n", (int)m.stride(1), (int)m(1,2)); }
