#include <spanstream>
#include <cstdio>
int main(){ char b1[8]{}, b2[8]{}; std::ospanstream a(b1), b(b2);
  a << "aa"; b << "bb";
  a.swap(b);
  std::printf("%c %c\n", b1[1], b2[1]); }
