#include <atomic>
#include <cstdio>
int main(){
  std::atomic<unsigned> a(0xF0u);
  unsigned p = std::atomic_fetch_xor(&a, 0xFFu);
  std::printf("p=%u now=%u\n", p, a.load());
}
