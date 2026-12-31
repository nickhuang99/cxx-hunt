#include <atomic>
#include <cstdio>
int main(){
  std::atomic_flag f = ATOMIC_FLAG_INIT;
  bool first = f.test_and_set();
  bool second = f.test_and_set();
  std::printf("%d %d\n", (int)first, (int)second);
}
