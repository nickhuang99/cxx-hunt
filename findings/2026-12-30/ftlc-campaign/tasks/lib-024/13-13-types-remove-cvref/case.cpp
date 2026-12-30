#include <type_traits>
#include <cstdio>
int main(){
  printf("%d %d %d %d %d\n", (int)std::is_same_v<std::remove_cvref_t<const int&>, int>,
         (int)std::is_same_v<std::remove_cvref_t<volatile int&&>, int>,
         (int)std::is_same_v<std::remove_cvref_t<int[]>, int[]>,
         (int)std::is_same_v<std::remove_cvref_t<const int* const>, const int*>,
         (int)std::is_same_v<std::remove_cvref_t<const int(&)[3]>, int[3]>);
}
