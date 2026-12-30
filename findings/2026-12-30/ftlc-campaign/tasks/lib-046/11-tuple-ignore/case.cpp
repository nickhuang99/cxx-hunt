// std::ignore (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/tuple/ignore.html
#include <tuple>
#include <cstdio>
int main(){ int a=0, b=0; std::tie(a, std::ignore, b) = std::make_tuple(1, 2, 3);
  printf("%d %d\n", a, b); return 0; }
