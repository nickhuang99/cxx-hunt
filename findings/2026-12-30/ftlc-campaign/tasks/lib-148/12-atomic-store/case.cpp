#include <atomic>
#include <cstdio>
int main(){
  std::atomic<int> a(1);
  a.store(42, std::memory_order_relaxed);
  std::printf("%d\n", a.load());
}
