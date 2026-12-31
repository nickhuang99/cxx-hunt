#include <atomic>
#include <cstdio>
int main(){
  std::atomic<unsigned> a(0x10u);
  unsigned p = std::atomic_fetch_or(&a, 0x03u);
  std::printf("p=%u now=%u\n", p, a.load());
}
