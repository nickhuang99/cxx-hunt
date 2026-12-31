#include <atomic>
#include <cstdio>
int main(){
  std::atomic<int> a(1);
  a.store(5);
  std::atomic_thread_fence(std::memory_order_seq_cst);
  std::printf("%d\n", a.load());
}
