// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <atomic>
#include <cstdio>
int main(){ int x = 0;
  std::atomic_ref<int> r(x);
  printf("%d\n", (int)(r.address() == &x)); }
