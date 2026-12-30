#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{0};
  int r = a.fetch_add(2); a.store(5);
  printf("%d %d\n", r, a.load()); }
