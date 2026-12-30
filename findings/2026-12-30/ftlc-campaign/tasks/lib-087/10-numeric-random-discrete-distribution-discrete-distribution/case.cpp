// numeric/random/discrete distribution/discrete distribution — ctor from weights / param_type (C++11 [rand.dist.samp.discrete])
#include <random>
#include <cstdio>
#include <cmath>
int main(){
  std::discrete_distribution<int> a{1,1,2};
  auto p=a.probabilities();
  std::printf("n=%zu p0=%g p2=%g\n", p.size(), p[0], p[2]);
  std::discrete_distribution<int> b(3, 0.0, 3.0, [](double x){ return x; });   // nw, xmin, xmax, fw
  std::printf("eq_w=%g\n", b.probabilities()[0]);
  auto pt=std::discrete_distribution<int>::param_type{0.25,0.75};
  std::printf("pt_n=%zu\n", pt.probabilities().size());
  return 0;
}
