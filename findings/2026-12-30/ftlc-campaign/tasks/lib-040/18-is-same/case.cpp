// std::is_same (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_same.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d %d\n", (int)std::is_same_v<int,int>, (int)std::is_same_v<int,long>, (int)std::is_same_v<const int,int>); return 0; }
