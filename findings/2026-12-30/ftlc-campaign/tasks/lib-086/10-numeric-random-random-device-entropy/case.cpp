// numeric/random/random device/entropy — std::random_device::entropy() (C++11 [rand.device])
#include <random>
#include <cstdio>
int main(){
  std::random_device rd;
  double e=rd.entropy();
  std::printf("entropy_nonneg=%d finite=%d\n", (int)(e>=0.0), (int)(e==e));
  std::printf("is_double=%d\n", (int)sizeof(e)==sizeof(double));
  return 0;
}
