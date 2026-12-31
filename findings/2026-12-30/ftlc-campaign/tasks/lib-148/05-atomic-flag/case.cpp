#include <atomic>
#include <cstdio>
int main(){
  std::atomic_flag f;
  f.clear();
  bool a = f.test_and_set();
  bool b = f.test_and_set();
  std::printf("%d %d\n", (int)a, (int)b);
}
