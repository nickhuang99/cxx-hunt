#include <spanstream>
#include <cstdio>
#include <utility>
int main(){ char a[8] = {}, b[8] = {};
  std::spanbuf s1(std::span<char>(a, 8), std::ios_base::out);
  std::spanbuf s2(std::span<char>(b, 8), std::ios_base::out);
  s1.sputn("one", 3);
  s2.sputn("two", 3);
  std::swap(s1, s2);
  s1.sputn("!", 1);
  std::swap(s1, s2);
  printf("[%.8s][%.8s]\n", a, b); }
