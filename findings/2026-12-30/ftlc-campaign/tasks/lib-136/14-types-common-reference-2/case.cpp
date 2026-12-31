#include <type_traits>
#include <concepts>
#include <cstdio>
int main(){
  static_assert(std::is_same_v<std::common_reference_t<int&, const int&>, const int&>);
  static_assert(std::common_reference_with<int&, const int&>);
  std::printf("crw=%d\n", (int)std::common_reference_with<int&, const int&>);
}
