// std::is_unsigned (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_unsigned.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d %d %d\n", (int)std::is_unsigned_v<unsigned>, (int)std::is_unsigned_v<int>, (int)std::is_unsigned_v<bool>, (int)std::is_unsigned_v<unsigned long long>); return 0; }
