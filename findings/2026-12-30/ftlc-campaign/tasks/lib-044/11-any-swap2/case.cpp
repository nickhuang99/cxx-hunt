// std::swap(std::any) (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/any/swap2.html
#include <any>
#include <cstdio>
int main(){ std::any a = 1, b = 2; swap(a, b); printf("%d %d\n", std::any_cast<int>(a), std::any_cast<int>(b)); return 0; }
