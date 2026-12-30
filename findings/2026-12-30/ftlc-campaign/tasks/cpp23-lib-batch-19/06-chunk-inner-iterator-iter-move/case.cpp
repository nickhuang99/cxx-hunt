// cpp23-lib-batch-19 / iter_move (chunk_view::inner-iterator)
// page: ranges/chunk view/inner iterator/iter move | C++23 | paper: P2442R1
#include <ranges>
#include <sstream>
#include <string>
#include <cstdio>
int main(){
  std::istringstream iss{"ABCDEFGHIJ"};
  auto ch = std::ranges::istream_view<char>(iss) | std::views::chunk(4);
  auto outer = ch.begin();
  auto blk = *outer;
  auto i1 = blk.begin();
  auto m = std::ranges::iter_move(i1);
  std::printf("moved=%c next=%c\n", m, *i1);
  return 0;
}
