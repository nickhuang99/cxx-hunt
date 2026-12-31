#include <atomic>
#include <cstdio>
int main(){
  std::atomic<int> a(1);
  int exp = 1;
  bool r1 = std::atomic_compare_exchange_strong(&a, &exp, 9);
  int exp2 = 1;
  bool r2 = std::atomic_compare_exchange_strong(&a, &exp2, 7);
  std::printf("%d %d exp2=%d val=%d\n", (int)r1, (int)r2, exp2, a.load());
}
