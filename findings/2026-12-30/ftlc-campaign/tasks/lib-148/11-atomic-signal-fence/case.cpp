#include <atomic>
#include <cstdio>
int main(){
  int x = 1;
  std::atomic_signal_fence(std::memory_order_seq_cst);
  std::printf("%d\n", x);
}
