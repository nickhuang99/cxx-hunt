#include <spanstream>
#include <cstdio>
#include <type_traits>
int main(){ char a[16] = {}, b[16] = {};
  std::ospanstream os(std::span<char>(a, 16));
  os << "hi " << 7;
  std::ospanstream os2(std::move(os));
  os2 << '!';
  printf("[%.16s] cp=%d mv=%d\n", a, (int)std::is_copy_constructible_v<std::ospanstream>,
         (int)std::is_move_constructible_v<std::ospanstream>);
  (void)b; }
