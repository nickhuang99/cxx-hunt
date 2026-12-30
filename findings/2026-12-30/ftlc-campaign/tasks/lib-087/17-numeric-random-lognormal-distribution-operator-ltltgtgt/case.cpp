// numeric/random/lognormal distribution/operator ltltgtgt — stream roundtrip (C++11 [rand.dist.norm.lognormal])
#include <random>
#include <sstream>
#include <cstdio>
int main(){
  std::lognormal_distribution<double> a(1.5, 0.25);
  std::ostringstream os; os << a;
  std::lognormal_distribution<double> b; std::istringstream is(os.str()); is >> b;
  std::printf("eq=%d m=%g s=%g\n", (int)(a==b), b.m(), b.s());
  std::istringstream bad("x"); bad >> b;
  std::printf("fail=%d\n", (int)bad.fail());
  return 0;
}
