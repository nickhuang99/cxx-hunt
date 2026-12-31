#include <atomic>
#include <cstdio>
int main(){
  std::atomic<int> a{1};
  int expected = 1;
  bool ok = a.compare_exchange_strong(expected, 2);
  std::printf("%d %d\n", ok ? 1 : 0, a.load());
  return 0;
}
