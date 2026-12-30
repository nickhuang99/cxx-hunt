// std::tuple_cat (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/tuple/tuple_cat.html
#include <tuple>
#include <cstdio>
int main(){ auto t = std::tuple_cat(std::make_tuple(1), std::make_tuple('a', 2.5), std::make_tuple(true));
  printf("%d %c %.1f %d %zu\n", std::get<0>(t), std::get<1>(t), std::get<2>(t), (int)std::get<3>(t), std::tuple_size_v<decltype(t)>); return 0; }
