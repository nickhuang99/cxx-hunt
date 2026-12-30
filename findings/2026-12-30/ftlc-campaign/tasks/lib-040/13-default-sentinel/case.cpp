// std::default_sentinel (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/default_sentinel.html
#include <iterator>
#include <cstdio>
#include <type_traits>
int main(){ std::default_sentinel_t s{}; (void)s;
  printf("%d\n", (int)std::is_empty_v<std::default_sentinel_t>); return 0; }
