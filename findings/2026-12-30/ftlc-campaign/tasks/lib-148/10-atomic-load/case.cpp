#include <atomic>
#include <cstdio>
int main(){
  std::atomic<int> a(3);
  a.store(8, std::memory_order_release);
  std::printf("%d\n", a.load(std::memory_order_acquire));
}
