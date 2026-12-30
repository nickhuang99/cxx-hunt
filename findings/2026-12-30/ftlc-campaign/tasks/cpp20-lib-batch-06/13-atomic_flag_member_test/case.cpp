#include <atomic>
#include <cstdio>
int main(){
  std::atomic_flag f = ATOMIC_FLAG_INIT;
  bool a = f.test();
  bool b = f.test(std::memory_order_acquire);
  f.test_and_set();
  bool c = f.test(std::memory_order_seq_cst);
  f.clear();
  bool d = f.test(std::memory_order_relaxed);
  const std::atomic_flag& cf = f;
  std::printf("a=%d b=%d c=%d d=%d cf=%d\n", (int)a, (int)b, (int)c, (int)d, (int)cf.test());
  return 0;
}
