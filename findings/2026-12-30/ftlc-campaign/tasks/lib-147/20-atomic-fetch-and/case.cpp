#include <atomic>
#include <cstdio>
int main(){
  std::atomic<unsigned> a(0xF0u);
  unsigned prev = std::atomic_fetch_and(&a, 0x3Cu);
  std::printf("prev=%u now=%u\n", prev, a.load());
}
