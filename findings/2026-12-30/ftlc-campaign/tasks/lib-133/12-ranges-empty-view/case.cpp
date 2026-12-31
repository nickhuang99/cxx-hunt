#include <ranges>
#include <cstdio>
int main(){
  std::ranges::empty_view<int> e;
  static_assert(std::ranges::view<decltype(e)>);
  std::printf("empty=%d begin_eq_end=%d size=%d\n", (int)std::ranges::empty(e), (int)(e.begin() == e.end()), (int)e.size());
}
