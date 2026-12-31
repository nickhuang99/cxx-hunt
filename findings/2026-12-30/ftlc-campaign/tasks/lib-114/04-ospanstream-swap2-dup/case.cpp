#include <spanstream>
#include <cstdio>
#include <utility>
int main(){ char b1[8]{}, b2[8]{}; std::ospanstream a(b1), b(b2);
  a << "x"; b << "yy";
  swap(a, b);            // ADL
  std::printf("%d %c\n", (int)noexcept(swap(a,b)), b1[1]); }
