#include <spanstream>
#include <cstdio>
#include <utility>
int main(){ char b1[8]{}, b2[8]{}; std::spanbuf a(std::span<char>(b1)), b(std::span<char>(b2));
  swap(a, b);
  std::printf("%d %d\n", (int)(a.span().data()==b2), (int)(b.span().data()==b1)); }
