#include <type_traits>
#include <cstdio>
int main(){
  static_assert(std::is_same_v<std::common_reference_t<int&, int&>, int&>);
  std::printf("cr=%d\n", 1);
}
