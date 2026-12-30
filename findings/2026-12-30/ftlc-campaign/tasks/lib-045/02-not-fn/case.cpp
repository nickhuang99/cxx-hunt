// std::not_fn (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/not_fn.html
#include <functional>
#include <cstdio>
int main(){ auto f = std::not_fn([](int x){ return x > 0; });
  printf("%d %d\n", (int)f(1), (int)f(-1)); return 0; }
