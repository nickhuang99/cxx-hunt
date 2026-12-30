// numeric/random/discrete distribution/operator ltltgtgt — stream roundtrip (C++11 [rand.dist.samp.discrete])
#include <random>
#include <sstream>
#include <cstdio>
int main(){
  std::discrete_distribution<int> a{1,2,3};
  std::ostringstream os; os << a;
  std::discrete_distribution<int> b; std::istringstream is(os.str()); is >> b;
  std::printf("roundtrip=%d nonempty=%d\n", (int)(a==b), (int)!os.str().empty());
  std::istringstream bad("junk"); bad >> b;
  std::printf("failbit=%d\n", (int)bad.fail());
  return 0;
}
