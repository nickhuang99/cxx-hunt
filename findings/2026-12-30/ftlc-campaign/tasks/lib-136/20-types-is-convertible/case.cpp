#include <type_traits>
#include <cstdio>
int main(){
  std::printf("%d %d %d\n", (int)std::is_convertible_v<int, double>, (int)std::is_convertible_v<int*, const int*>,
              (int)std::is_convertible_v<double, int*>);
}
