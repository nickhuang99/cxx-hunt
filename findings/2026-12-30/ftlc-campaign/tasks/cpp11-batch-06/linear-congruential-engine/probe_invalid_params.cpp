#include <random>
#include <cstdio>
int main(){
  // known #1002 item 2/3/4/5 at -std=c++11
  // 1. lcg a >= m (ill-formed)
  std::linear_congruential_engine<unsigned, 11, 0, 10> e1;
  std::printf("lcg-invalid-accepted=%d\n", e1()==0 || true);
  return 0;
}
