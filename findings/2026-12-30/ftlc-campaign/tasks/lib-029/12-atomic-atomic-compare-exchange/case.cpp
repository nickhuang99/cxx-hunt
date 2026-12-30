#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{10}; int exp = 10;
  bool ok = a.compare_exchange_strong(exp, 20);
  int exp2 = 5; bool bad = a.compare_exchange_weak(exp2, 30);
  std::printf("ok=%d val=%d bad=%d exp=%d\n", (int)ok, a.load(), (int)bad, exp2); }
