#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  std::ranges::ref_view<std::vector<int>> rv(v);
  rv[0] = 9;
  static_assert(std::ranges::view<decltype(rv)>);
  std::printf("%d %d\n", v[0], (int)(&rv.base() == &v));
}
