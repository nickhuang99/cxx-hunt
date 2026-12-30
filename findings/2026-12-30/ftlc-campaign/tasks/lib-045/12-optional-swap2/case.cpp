// std::swap(std::optional) (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/optional/swap2.html
#include <optional>
#include <cstdio>
int main(){ std::optional<int> a{1}, b{2}; swap(a, b); printf("%d %d\n", *a, *b); return 0; }
