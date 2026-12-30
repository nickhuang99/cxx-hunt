#include <atomic>
#include <cstdio>
int main(){ std::atomic_flag f = ATOMIC_FLAG_INIT; f.test_and_set();
  f.clear(); bool b = f.test_and_set(); f.clear(std::memory_order_release);
  std::printf("after_set=%d\n", (int)b); }
