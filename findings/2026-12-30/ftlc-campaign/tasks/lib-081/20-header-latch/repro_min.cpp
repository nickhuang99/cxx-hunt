// header/latch — <latch> is C++20 (P1135); std::latch is not available under -std=c++11
#include <latch>
#include <cstdio>
int main(){
  std::latch l(1);
  std::printf("ok=%d\n", 1);
  return 0;
}
