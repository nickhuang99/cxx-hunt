// numeric/random/lognormal distribution/operator() — sample + params overload (C++11 [rand.dist.norm.lognormal])
#include <random>
#include <cstdio>
#include <cmath>
int main(){
  std::mt19937 g(2);
  std::lognormal_distribution<double> d(0.0, 0.25);
  double x=d(g);
  std::printf("pos_finite=%d\n", (int)(x>0 && std::isfinite(x)));
  double y=d(g, std::lognormal_distribution<double>::param_type(0.0,0.0));
  std::printf("s0=%g\n", (y==1.0 ? 1.0 : 0.0));
  std::printf("mean_kept=%g\n", d.m());
  return 0;
}
