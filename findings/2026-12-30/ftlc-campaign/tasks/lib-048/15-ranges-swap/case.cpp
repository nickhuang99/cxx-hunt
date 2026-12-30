// std::ranges::swap (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/ranges/swap.html
#include <ranges>
#include <cstdio>
int main(){ int a=1,b=2; std::ranges::swap(a,b); return a==2?0:1; }
