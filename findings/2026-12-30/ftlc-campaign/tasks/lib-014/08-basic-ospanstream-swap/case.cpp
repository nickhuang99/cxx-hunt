#include <spanstream>
#include <cstdio>
int main(){ char a[16] = {}, b[16] = {};
  std::ospanstream x(std::span<char>(a, 16)), y(std::span<char>(b, 16));
  x << "xx";
  y << "yy";
  x.swap(y);
  x << '!';
  printf("[%.16s][%.16s]\n", a, b); }
