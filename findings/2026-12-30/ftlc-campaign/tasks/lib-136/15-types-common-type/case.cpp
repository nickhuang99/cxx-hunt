#include <type_traits>
#include <cstdio>
int main(){
  static_assert(std::is_same_v<std::common_type_t<int, double>, double>);
  std::printf("ct=%d\n", (int)std::is_same_v<std::common_type_t<char, short>, int>);
}
