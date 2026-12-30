// numeric/random/exponential distribution/operator ltltgtgt — stream roundtrip (C++11 [rand.dist.uni.exponential])
#include <random>
#include <sstream>
#include <cstdio>
int main(){
  std::exponential_distribution<double> a(2.5);
  std::ostringstream os; os << a;
  std::exponential_distribution<double> b; std::istringstream is(os.str()); is >> b;
  std::printf("eq=%d lambda=%g\n", (int)(a==b), b.lambda());
  std::istringstream bad("?"); bad >> b;
  std::printf("fail=%d\n", (int)bad.fail());
  return 0;
}
