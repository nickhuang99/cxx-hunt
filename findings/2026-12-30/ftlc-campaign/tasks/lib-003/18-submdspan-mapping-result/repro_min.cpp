// minimal repro
#include <mdspan>
#include <cstdio>
int main(){ std::submdspan_mapping_result<std::layout_right::mapping<std::extents<int,2,2>>> r{};
  printf("%zu\n", r.offset); }
