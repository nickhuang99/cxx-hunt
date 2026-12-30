#include <spanstream>
#include <cstdio>
int main(){ char a[8], b[8];
  std::spanbuf s1(a), s2(b);
  s1 << 1; s2 << 2;
  s1.swap(s2);
  printf("[%s][%s]\n", a, b); }
