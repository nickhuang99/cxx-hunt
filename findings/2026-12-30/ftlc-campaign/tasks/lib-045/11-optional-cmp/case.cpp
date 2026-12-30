// std::optional comparison (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/optional/operator_cmp.html
#include <optional>
#include <cstdio>
int main(){ std::optional<int> a{1}, b{2}, c;
  printf("%d %d %d %d\n", (int)(a==a), (int)(a<b), (int)(a==c), (int)(c==std::nullopt)); return 0; }
