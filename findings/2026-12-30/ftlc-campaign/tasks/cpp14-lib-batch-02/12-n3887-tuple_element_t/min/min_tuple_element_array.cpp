#include <tuple>
#include <array>
#include <cstdio>
int main(){
  using A3 = int[3];
  std::printf("%d\n", (int)sizeof(std::tuple_element_t<0, A3>));
  return 0;
}
