// cpp23-lib-batch-19 / (constructor) (chunk_view::outer-iterator)
// page: ranges/chunk view/outer iterator/outer iterator | C++23 | paper: P2442R1
#include <ranges>
#include <sstream>
#include <string>
#include <cstdio>
#include <utility>
int main(){
  std::istringstream iss{"ABCDEFGHIJ"};
  auto ch = std::ranges::istream_view<char>(iss) | std::views::chunk(4);
  auto o1 = ch.begin();
  auto o2 = std::move(o1);        // move-construct outer-iterator
  auto blk = *o2;
  std::printf("blk1=");
  for (char c : blk) std::printf("%c", c);
  std::printf("\n");
  return 0;
}
