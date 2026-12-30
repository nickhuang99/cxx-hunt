// numeric/random/poisson distribution/min — min() is 0 (C++11 [rand.dist.pois.poisson])
#include <random>
#include <cstdio>
int main(){
  std::poisson_distribution<int> d(4.0);
  std::printf("min=%d zero=%d\n", d.min(), (int)(d.min()==0));
  std::mt19937 g(1);
  int lo=1<<30;
  for(int i=0;i<500;i++){ int v=d(g); if(v<lo) lo=v; }
  std::printf("lo>=min=%d\n", (int)(lo>=d.min()));
  return 0;
}
