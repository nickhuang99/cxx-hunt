#include <type_traits>
#include <cstdio>
int main(){
  std::printf("%d %d %d\n", (int)std::is_bounded_array_v<int[3]>, (int)std::is_bounded_array_v<int[]>,
              (int)std::is_bounded_array_v<int>);
}
