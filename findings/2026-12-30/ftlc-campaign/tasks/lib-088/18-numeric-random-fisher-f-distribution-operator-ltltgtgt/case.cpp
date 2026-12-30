// numeric/random/fisher f distribution/operator ltltgtgt — stream roundtrip (C++11 [rand.dist.pois.fisher_f])
#include <random>
#include <sstream>
#include <cstdio>
int main(){
  std::fisher_f_distribution<double> a(2.5, 3.5);
  std::ostringstream os; os << a;
  std::fisher_f_distribution<double> b; std::istringstream is(os.str()); is >> b;
  std::printf("eq=%d m=%g n=%g\n", (int)(a==b), b.m(), b.n());
  std::istringstream bad("zz"); bad >> b; std::printf("fail=%d\n", (int)bad.fail());
  return 0;
}
