// minimal repro
#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{5};
  int r = std::atomic_fetch_min(&a, 2);
  int r2 = std::atomic_fetch_min_explicit(&a, 1, std::memory_order_acq_rel);
  printf("%d %d %d\n", r, r2, a.load()); }
