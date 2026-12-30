#include <spanstream>
#include <cstdio>
#include <type_traits>
int main(){ char a[16] = {}, b[16] = {};
  std::ospanstream x(std::span<char>(a, 16)), y(std::span<char>(b, 16));
  x << "abc";
  y = std::move(x);
  y << "d";
  printf("[%.16s] cp=%d mv=%d\n", b, (int)std::is_copy_assignable_v<std::ospanstream>,
         (int)std::is_move_assignable_v<std::ospanstream>);
  (void)a; }
