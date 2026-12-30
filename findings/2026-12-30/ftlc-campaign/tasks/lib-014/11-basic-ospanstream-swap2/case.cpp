#include <spanstream>
#include <cstdio>
#include <utility>
int main(){ char a[16] = {}, b[16] = {};
  std::ospanstream x(std::span<char>(a, 16)), y(std::span<char>(b, 16));
  x << "11";
  y << "22";
  std::swap(x, y);
  x << 'X';
  printf("[%.16s][%.16s]\n", a, b); }
