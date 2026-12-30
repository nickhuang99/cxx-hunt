#include <atomic>
#include <cstdio>
int main(){ std::atomic_flag f = ATOMIC_FLAG_INIT;
  bool a = f.test_and_set(); bool b = f.test_and_set(std::memory_order_acquire);
  std::printf("a=%d b=%d\n", (int)a, (int)b); }
