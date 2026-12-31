#include <ranges>
#include <vector>
#include <tuple>
#include <cstdio>
int main(){
  using V = std::vector<int>;
  using R = std::ranges::subrange<V::iterator, V::iterator>;
  static_assert(std::is_same_v<std::tuple_element_t<0, R>, V::iterator>);
  static_assert(std::is_same_v<std::tuple_element_t<1, R>, V::iterator>);
  std::printf("te=%d\n", 1);
}
