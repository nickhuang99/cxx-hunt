#include <spanstream>
#include <cstdio>
int main(){ char b1[8]{}, b2[8]{}; std::spanbuf a(std::span<char>(b1)), b(std::span<char>(b2));
  a.sputn("ab",2); b.swap(a);
  std::printf("%d %d\n", (int)(b.span().data()==b1), (int)(a.span().data()==b2)); }
