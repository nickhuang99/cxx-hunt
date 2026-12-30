// deduction guides for std::tuple (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/tuple/deduction_guides.html
#include <tuple>
#include <type_traits>
#include <cstdio>
int main(){ std::tuple t{1, 2.5, 'a'};
  printf("%d %d\n", (int)std::is_same<decltype(t), std::tuple<int,double,char>>::value, std::get<0>(t)); return 0; }
