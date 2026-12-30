// minimal repro
#include <atomic>
#include <cstdio>
int main(){ int x = 4;
  std::atomic_ref<int> r(x);
  int old = r.fetch_max(10, std::memory_order_relaxed);
  printf("%d %d\n", old, x); }
