// minimal repro
#include <atomic>
#include <cstdio>
int main(){ unsigned x = 40;
  std::atomic_ref<unsigned> r(x);
  unsigned old = r.fetch_min(15u, std::memory_order_acq_rel);
  printf("%u %u\n", old, x); }
