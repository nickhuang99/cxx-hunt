#include <type_traits>
#include <cstdio>
int main(){
  static_assert(std::is_same_v<std::decay_t<const int&>, int>);
  static_assert(std::is_same_v<std::decay_t<int[3]>, int*>);
  std::printf("decay=%d\n", 1);
}
