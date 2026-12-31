#include <type_traits>
#include <cstdio>
int main(){
  static_assert(std::is_same<std::enable_if<true, int>::type, int>::value);
  std::printf("%d\n", (int)std::is_same<int, int>::value);
}
