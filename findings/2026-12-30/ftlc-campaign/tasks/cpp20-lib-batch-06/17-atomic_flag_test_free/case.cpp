#include <atomic>
#include <cstdio>
int main(){
  std::atomic_flag f = ATOMIC_FLAG_INIT;
  bool a = std::atomic_flag_test(&f);
  f.test_and_set();
  bool b = std::atomic_flag_test(&f);
  const std::atomic_flag& cf = f;
  bool c = std::atomic_flag_test(&cf);
  f.clear();
  std::printf("a=%d b=%d c=%d d=%d\n", (int)a, (int)b, (int)c, (int)std::atomic_flag_test(&f));
  return 0;
}
