#include <stdatomic.h>
#include <cstdio>
int main(){ atomic_int a = 0;
  atomic_fetch_add(&a, 3);
  printf("%d\n", atomic_load(&a)); }
