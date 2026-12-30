#include <atomic>
#include <cstdio>
int main(){
  std::atomic_flag f = ATOMIC_FLAG_INIT;
  bool a = std::atomic_flag_test_explicit(&f, std::memory_order_seq_cst);
  f.test_and_set();
  bool b = std::atomic_flag_test_explicit(&f, std::memory_order_acquire);
  f.clear();
  bool c = std::atomic_flag_test_explicit(&f, std::memory_order_relaxed);
  std::printf("a=%d b=%d c=%d\n", (int)a, (int)b, (int)c);
  return 0;
}
