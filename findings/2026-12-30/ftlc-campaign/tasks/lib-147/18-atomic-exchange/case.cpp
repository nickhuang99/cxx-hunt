#include <atomic>
#include <cstdio>
int main(){
  std::atomic<int> a(4);
  int old = std::atomic_exchange(&a, 11);
  std::printf("old=%d new=%d\n", old, a.load());
}
