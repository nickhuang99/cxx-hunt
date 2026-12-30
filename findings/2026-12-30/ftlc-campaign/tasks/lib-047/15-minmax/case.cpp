// std::minmax (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/minmax.html
#include <algorithm>
#include <cstdio>
int main(){ auto p = std::minmax({3, 1, 4}); printf("%d %d\n", p.first, p.second); return 0; }
