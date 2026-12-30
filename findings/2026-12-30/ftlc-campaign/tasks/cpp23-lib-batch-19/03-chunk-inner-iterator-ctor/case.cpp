// cpp23-lib-batch-19 / (constructor) (chunk_view::inner-iterator)
// page: ranges/chunk view/inner iterator/inner iterator | C++23 | paper: P2442R1
#include <ranges>
#include <sstream>
#include <string>
#include <cstdio>
#include <utility>
int main(){
  std::istringstream iss{"ABCDEFGHIJ"};
  auto ch = std::ranges::istream_view<char>(iss) | std::views::chunk(4);
  auto outer = ch.begin();
  auto blk = *outer;              // outer_iterator::value_type
  auto i1 = blk.begin();
  std::printf("first=%c\n", *i1);
  auto i2 = std::move(i1);        // move-construct inner-iterator (defaulted)
  std::printf("i2=%c\n", *i2);
  std::printf("next=%c\n", *++i2);
  return 0;
}
