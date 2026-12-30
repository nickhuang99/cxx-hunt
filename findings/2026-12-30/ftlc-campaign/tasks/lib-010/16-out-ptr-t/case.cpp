#include <memory>
#include <cstdio>
void make(int** p){ static int v = 5; *p = &v; }
int main(){ int* raw = nullptr;
  make(std::out_ptr(raw));
  printf("%d\n", *raw); }
