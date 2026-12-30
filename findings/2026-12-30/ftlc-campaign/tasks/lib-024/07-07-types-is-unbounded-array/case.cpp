#include <type_traits>
#include <cstdio>
int main(){
  printf("%d %d %d\n", (int)std::is_unbounded_array<int[]>::value,
         (int)std::is_unbounded_array_v<int[3]>, (int)std::is_unbounded_array_v<int>);
}
