// min: chunk_view inner range falsely sized_range for bidirectional list base
#include <ranges>
#include <list>
#include <cstdio>
int main(){
  std::list<int> l{1,2,3,4,5};
  auto ch = std::views::chunk(l, 2);
  auto inner = ch.front();
  std::printf("inner_sized=%d\n", (int)std::ranges::sized_range<decltype(inner)>);
}
