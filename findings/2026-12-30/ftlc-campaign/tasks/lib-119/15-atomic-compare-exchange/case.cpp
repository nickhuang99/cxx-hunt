#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{5}; int e = 5, e2 = 1;
  bool ok1 = a.compare_exchange_strong(e, 10);
  bool ok2 = a.compare_exchange_weak(e2, 20);
  std::printf("%d %d %d %d\n", (int)ok1, a.load(), (int)ok2, e2); }
