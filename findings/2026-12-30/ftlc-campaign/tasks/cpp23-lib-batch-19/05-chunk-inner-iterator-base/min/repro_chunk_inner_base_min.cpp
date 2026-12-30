#include <ranges>
#include <sstream>
#include <cstdio>
int main(){
  std::istringstream iss{"ABCDEFGHIJ"};
  auto ch = std::ranges::istream_view<char>(iss) | std::views::chunk(4);
  auto blk = *ch.begin();
  auto i = blk.begin();
  std::printf("base=%c\n", *i.base());
  return 0;
}
