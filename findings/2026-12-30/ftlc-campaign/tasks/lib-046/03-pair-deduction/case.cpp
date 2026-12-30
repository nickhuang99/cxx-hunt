// deduction guides for std::pair (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/pair/deduction_guides.html
#include <utility>
#include <type_traits>
#include <cstdio>
int main(){ std::pair p{1, 2.5}; printf("%d %d\n", (int)std::is_same<decltype(p), std::pair<int,double>>::value, p.first); return 0; }
