#include <cstddef>
#include <cstdio>
int main(){ size_t s = sizeof(int); ptrdiff_t d = -1;
  printf("%d %zu %ld\n", (int)(s == 4), s, (long)d); }
