// minimal repro
#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{5};
  int r = std::atomic_fetch_max(&a, 9);
  printf("%d %d\n", r, a.load()); }
