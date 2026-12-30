// minimal repro
#include <atomic>
#include <cstdio>
int main(){ int x = 5;
  std::atomic_ref<int> r(x);
  int old = r.fetch_max(9);
  printf("%d %d\n", old, x); }
