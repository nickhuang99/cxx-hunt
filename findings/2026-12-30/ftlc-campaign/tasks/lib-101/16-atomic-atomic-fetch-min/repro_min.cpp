#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{5};
  int old = a.fetch_min(2);
  printf("%d %d\n", old, a.load()); }
