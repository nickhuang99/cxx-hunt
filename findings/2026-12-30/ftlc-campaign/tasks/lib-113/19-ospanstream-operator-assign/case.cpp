#include <spanstream>
#include <cstdio>
int main(){ char b1[8]{}, b2[8]{}; std::ospanstream a(b1), b(b2);
  a << 1; b = std::move(a); b << 22;
  std::printf("%d %d\n", (int)(b.span().data()==b1), (int)b1[0]); }
