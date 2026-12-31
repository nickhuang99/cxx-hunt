#include <atomic>
#include <cstdio>
int main(){ int x = 0;
  std::atomic_ref<int> r(x);
  r.store(1);
  r.notify_all();
  r.wait(0);
  printf("%d\n", x); }
