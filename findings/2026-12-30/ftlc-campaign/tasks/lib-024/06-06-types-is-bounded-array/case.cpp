#include <type_traits>
#include <cstdio>
int main(){
  printf("%d %d %d %d\n", (int)std::is_bounded_array<int[3]>::value,
         (int)std::is_bounded_array_v<int[2][3]>, (int)std::is_bounded_array_v<int>,
         (int)std::is_bounded_array_v<int[]>);
}
