#include <mdspan>
#include <cstdio>
int main(){ using E = std::dextents<int,2>; using M = std::layout_left::mapping<E>; std::mdspan<int,E,M> m(nullptr, 4, 4);
  auto r = std::submdspan_mapping(m.mapping(), std::full_extent, std::full_extent);
  std::printf("%zu\n", sizeof(r) ? 0 : 1); }
