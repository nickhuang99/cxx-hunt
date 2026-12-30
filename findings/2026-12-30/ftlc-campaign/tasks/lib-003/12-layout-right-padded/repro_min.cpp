// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <mdspan>
#include <cstdio>
int main(){ using M = std::layout_right_padded<2>::mapping<std::dextents<int,2>>;
  M m(std::dextents<int,2>{3,4}, 4);
  printf("%d %d\n", (int)m.stride(0), (int)m(1,2)); }
