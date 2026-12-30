#include <ranges>
#include <tuple>
#include <cstdio>
int main(){
  using S = std::ranges::subrange<int*>;
  printf("%d %d\n", (int)std::is_same_v<std::tuple_element_t<0, S>, int*>,
    (int)std::is_same_v<std::tuple_element_t<1, S>, int*>); }
