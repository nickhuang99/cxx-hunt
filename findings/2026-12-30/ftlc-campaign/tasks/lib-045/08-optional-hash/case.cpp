// std::hash<std::optional> (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/optional/hash.html
#include <optional>
#include <functional>
#include <cstdio>
int main(){ std::hash<std::optional<int>> h; std::optional<int> a{5}, b{5};
  printf("%d\n", (int)(h(a) == h(b))); return 0; }
