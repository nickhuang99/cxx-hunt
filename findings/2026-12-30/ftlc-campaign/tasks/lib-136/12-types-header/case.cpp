#include <type_traits>
#include <cstdio>
int main(){
  static_assert(std::is_same_v<std::remove_cv_t<const int>, int>);
  std::printf("same=%d\n", (int)std::is_same_v<int, int>);
}
