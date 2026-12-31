#include <stdatomic.h>
#include <cstdio>
int main(){ atomic_int a = 5; atomic_fetch_add(&a, 2); int e = 7;
  int ok = atomic_compare_exchange_strong(&a, &e, 9);
  std::printf("%d %d %d\n", (int)a, ok, e); }
