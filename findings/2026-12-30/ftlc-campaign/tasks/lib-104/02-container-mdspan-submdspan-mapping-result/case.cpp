#include <mdspan>
#include <cstdio>
int main(){ using R = std::submdspan_mapping_result<std::layout_right::mapping<std::extents<int,2,3>>>;
  R r{};
  std::printf("%zu\n", sizeof(r.offset)); }
