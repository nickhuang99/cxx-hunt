#include <type_traits>
#include <cstdio>
int main(){
  constexpr bool c = std::is_constant_evaluated();
  bool r = std::is_constant_evaluated();
  std::printf("c=%d r=%d\n", (int)c, (int)r);
}
