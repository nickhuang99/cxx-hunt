#include <spanstream>
#include <cstdio>
#include <utility>
int main(){ char a[8] = "xy", b[8] = "zw";
  std::spanbuf s1(std::span<char>(a, 8), std::ios_base::in | std::ios_base::out);
  std::spanbuf s2(std::span<char>(b, 8), std::ios_base::in | std::ios_base::out);
  using std::swap;
  swap(s1, s2);
  int c1 = s1.sbumpc(), c2 = s2.sbumpc();
  printf("%c %c\n", c1, c2); }
