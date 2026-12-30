// std::move (C++11) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/move.html
#include <utility>
#include <type_traits>
#include <cstdio>
int main(){ int x = 1; int&& r = std::move(x); printf("%d %d\n", r, (int)std::is_rvalue_reference<decltype(std::move(x))>::value); return 0; }
