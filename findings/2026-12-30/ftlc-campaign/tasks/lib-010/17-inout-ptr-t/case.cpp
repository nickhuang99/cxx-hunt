#include <memory>
#include <cstdio>
void bump(int** p){ static int v[2]; v[0] = **p + 1; *p = v; }
int main(){ int v = 1; int* raw = &v;
  bump(std::inout_ptr(raw));
  printf("%d\n", *raw); }
