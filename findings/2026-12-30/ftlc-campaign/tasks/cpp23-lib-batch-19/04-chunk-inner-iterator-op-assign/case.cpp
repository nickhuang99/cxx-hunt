// cpp23-lib-batch-19 / operator= (chunk_view::inner-iterator)
// page: ranges/chunk view/inner iterator/operator= | C++23 | paper: P2442R1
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
  auto i2 = blk.begin();
  ++i1;
  i2 = std::move(i1);             // move assignment
  std::printf("i2=%c\n", *i2);
  return 0;
}
