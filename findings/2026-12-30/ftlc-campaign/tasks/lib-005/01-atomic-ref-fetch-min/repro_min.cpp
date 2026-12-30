// minimal repro
#include <atomic>
#include <cstdio>
int main(){ int x = 7;
  std::atomic_ref<int> r(x);
  int old = r.fetch_min(3);
  printf("%d %d\n", old, x); }
