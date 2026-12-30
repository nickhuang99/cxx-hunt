// string/byte/atof — std::atof (C++11 [cstdlib])
#include <cstdlib>
#include <cstdio>
#include <cmath>
int main(){
  std::printf("a=%g b=%g c=%g\n", std::atof("3.5"), std::atof("  -2.5e2xyz"), std::atof("abc"));
  std::printf("inf=%d\n", (int)std::isinf(std::atof("1e999")));
  return 0;
}
