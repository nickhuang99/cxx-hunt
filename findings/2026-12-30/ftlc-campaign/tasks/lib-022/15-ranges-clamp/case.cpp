// std::ranges::clamp (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/clamp.html
#include <algorithm>
#include <cstdio>
int main(){ printf("%d %d %d\n", std::ranges::clamp(0, 1, 5), std::ranges::clamp(9, 1, 5), std::ranges::clamp(3, 1, 5)); return 0; }
