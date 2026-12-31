#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{5};
  int old = a.fetch_max(12);
  printf("%d %d\n", old, a.load()); }
