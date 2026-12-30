// header/barrier — <barrier> is C++20 (P1135); std::barrier is not available under -std=c++11
#include <barrier>
#include <cstdio>
int main(){
  std::barrier<> b(1);
  std::printf("ok=%d\n", 1);
  return 0;
}
