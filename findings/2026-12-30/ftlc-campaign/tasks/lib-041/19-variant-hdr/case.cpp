// header <variant> (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/variant.html
#include <variant>
#include <cstdio>
int main(){ std::variant<int,double> v = 2.5; printf("%d %.1f\n", (int)v.index(), std::get<double>(v)); return 0; }
