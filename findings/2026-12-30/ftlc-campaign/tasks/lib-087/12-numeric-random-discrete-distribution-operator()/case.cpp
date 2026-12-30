// numeric/random/discrete distribution/operator() — sample index in [0,n) with p(g,params) (C++11 [rand.dist.samp.discrete])
#include <random>
#include <cstdio>
int main(){
  std::mt19937 g(5);
  std::discrete_distribution<int> d{0,0,1};   // only index 2 has weight
  std::printf("zero_w=%d\n", d(g));
  std::discrete_distribution<int> e{1,1};
  int c0=0;
  for(int i=0;i<400;i++) if(e(g)==0) c0++;
  std::printf("in_range=%d both_seen=%d\n", (int)(e.min()==0 && e.max()==1), (int)(c0>0 && c0<400));
  std::discrete_distribution<int> f{{1,1}};
  std::printf("params=%d\n", f(g, std::discrete_distribution<int>::param_type{1}));
  return 0;
}
