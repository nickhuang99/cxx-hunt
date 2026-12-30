#include <atomic>
#include <cstdio>
int main(){ long x = 1;
  std::atomic_ref<long> r(x);
  auto p = r.address();
  *p = 5;
  printf("%ld %d\n", x, (int)(p == &x)); }
