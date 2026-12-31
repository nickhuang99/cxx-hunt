#include <atomic>
#include <cstdio>
int main(){
  std::printf("%d %d %d\n", (int)(std::memory_order_relaxed != std::memory_order_seq_cst),
              (int)(std::memory_order_acquire != std::memory_order_release),
              (int)(std::memory_order_seq_cst >= std::memory_order_relaxed));
}
