#include <atomic>
#include <cstdio>
int main(){ std::atomic<unsigned> a{7u};
  unsigned old = a.fetch_min(3u, std::memory_order_acq_rel);
  printf("%u %u\n", old, a.load()); }
