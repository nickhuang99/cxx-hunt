#include <atomic>
#include <cstdio>
int main(){
  std::atomic_flag f = ATOMIC_FLAG_INIT;
  f.test_and_set();
  f.clear();
  std::printf("%d\n", (int)f.test_and_set());
}
