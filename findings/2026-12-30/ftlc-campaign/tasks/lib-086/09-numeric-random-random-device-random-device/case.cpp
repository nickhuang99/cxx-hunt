// numeric/random/random device/random device — std::random_device ctors and operator() (C++11 [rand.device])
#include <random>
#include <cstdio>
int main(){
  std::random_device rd;
  unsigned a=rd(), b=rd();
  std::printf("result_type=%d min=%u max=%u\n", (int)(sizeof(rd())==sizeof(unsigned)), std::random_device::min(), std::random_device::max());
  std::printf("range=%d\n", (int)(a>=std::random_device::min() && a<=std::random_device::max()));
  std::printf("ok=1\n");
  return 0;
}
