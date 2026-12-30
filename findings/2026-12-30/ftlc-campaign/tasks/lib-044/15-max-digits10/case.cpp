// std::numeric_limits::max_digits10 (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/numeric_limits/max_digits10.html
#include <limits>
#include <cstdio>
int main(){ printf("%d %d %d\n", std::numeric_limits<float>::max_digits10, std::numeric_limits<double>::max_digits10, std::numeric_limits<int>::max_digits10); return 0; }
