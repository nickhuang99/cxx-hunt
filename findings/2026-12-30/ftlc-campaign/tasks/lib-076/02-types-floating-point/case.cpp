// types/floating-point — fixed width floating-point types (std::float32_t etc., <stdfloat>, C++23 P1467);
// under -std=c++11 they must not be available
#include <stdfloat>
#include <cstdio>
int main(){
  std::float32_t x = 1.5f;
  std::printf("x=%g\n", (double)x);
  return 0;
}
