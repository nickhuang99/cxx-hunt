// numeric/random/exponential distribution/lambda — lambda() accessor (C++11 [rand.dist.uni.exponential])
#include <random>
#include <cstdio>
int main(){
  std::exponential_distribution<double> d(3.5);
  std::printf("lambda=%g eq=%d\n", d.lambda(), (int)(d.lambda()==3.5));
  std::exponential_distribution<float> f(0.5f);
  std::printf("f=%g\n", (double)f.lambda());
  return 0;
}
