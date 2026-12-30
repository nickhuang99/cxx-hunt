// cpp23-lib-batch-19 / base (chunk_view::inner-iterator)
// page: ranges/chunk view/inner iterator/base | C++23 | paper: P2442R1
#include <ranges>
#include <sstream>
#include <string>
#include <cstdio>
int main(){
  std::istringstream iss{"ABCDEFGHIJ"};
  auto iv = std::ranges::istream_view<char>(iss);
  auto ch = iv | std::views::chunk(4);
  auto outer = ch.begin();
  auto blk = *outer;
  auto i1 = blk.begin();
  const auto& b = i1.base();      // const iterator_t<V>&
  std::printf("base=%c\n", *b);
  ++i1;
  std::printf("after=%c base=%c\n", *i1, *i1.base());
  return 0;
}
