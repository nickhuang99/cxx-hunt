// std::tuple_size (C++11) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/tuple/size.html
#include <tuple>
#include <cstdio>
int main(){ printf("%zu %zu\n", std::tuple_size<std::tuple<int,char,double>>::value, std::tuple_size_v<std::tuple<int,int>>); return 0; }
