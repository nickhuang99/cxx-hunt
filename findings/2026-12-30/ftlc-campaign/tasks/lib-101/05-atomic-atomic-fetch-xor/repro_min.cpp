#include <atomic>
#include <cstdio>
int main(){ std::atomic<unsigned> a{0b1010u};
  unsigned r1 = std::atomic_fetch_xor(&a, 0b1111u);
  unsigned r2 = std::atomic_fetch_xor_explicit(&a, 1u, std::memory_order_relaxed);
  printf("%u %u %u\n", r1, r2, a.load()); }
