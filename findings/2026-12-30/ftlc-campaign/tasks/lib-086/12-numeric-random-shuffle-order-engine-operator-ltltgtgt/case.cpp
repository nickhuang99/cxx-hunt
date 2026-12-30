// numeric/random/shuffle order engine/operator ltltgtgt — stream insert/extract (C++11 [rand.adapt.shuf])
#include <random>
#include <sstream>
#include <cstdio>
int main(){
  std::shuffle_order_engine<std::minstd_rand, 16> a(9);
  a(); a();
  std::ostringstream os; os << a;
  std::shuffle_order_engine<std::minstd_rand, 16> b(1);
  std::istringstream is(os.str()); is >> b;
  std::printf("roundtrip=%d empty=%d\n", (int)(a==b), (int)os.str().empty());
  std::istringstream bad("garbage");
  std::shuffle_order_engine<std::minstd_rand, 16> c(2); bad >> c;
  std::printf("failbit=%d\n", (int)bad.fail());
  return 0;
}
