// numeric/random/lognormal distribution/min — min() is 0.0 (C++11 [rand.dist.norm.lognormal])
#include <random>
#include <cstdio>
int main(){
  std::lognormal_distribution<double> d(0.0, 1.0);
  std::printf("min=%g zero=%d\n", d.min(), (int)(d.min()==0.0));
  std::mt19937 g(1);
  double lo=1e300; for(int i=0;i<300;i++){ double v=d(g); if(v<lo) lo=v; }
  std::printf("lo>=min=%d\n", (int)(lo>=d.min()));
  return 0;
}
