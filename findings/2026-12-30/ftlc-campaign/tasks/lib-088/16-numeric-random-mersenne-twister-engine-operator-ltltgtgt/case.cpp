// numeric/random/mersenne twister engine/operator ltltgtgt — stream roundtrip (C++11 [rand.eng.mers])
#include <random>
#include <sstream>
#include <cstdio>
int main(){
  std::mt19937 a(9); a(); a();
  std::ostringstream os; os << a;
  std::mt19937 b; std::istringstream is(os.str()); is >> b;
  std::printf("eq=%d next_eq=%d\n", (int)(a==b), a()==b());
  std::istringstream bad("zzz"); bad >> b;
  std::printf("fail=%d\n", (int)bad.fail());
  return 0;
}
