#include <spanstream>
#include <cstdio>
#include <utility>
int main(){ char b1[8]{}, b2[8]{}; std::ospanstream a(b1), b(b2);
  a << "aa"; b << "bb";
  using std::swap; swap(a, b);
  std::printf("%c %c\n", b1[1], b2[1]); }
