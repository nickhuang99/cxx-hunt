#include <atomic>
#include <cstdio>
int main(){ std::atomic_flag f = ATOMIC_FLAG_INIT;
  f.test_and_set();
  std::atomic_flag_clear_explicit(&f, std::memory_order_relaxed);
  std::printf("%d\n", (int)f.test_and_set()); }
