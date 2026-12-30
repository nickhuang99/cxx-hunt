// std::tuple_element (C++11) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/tuple_element.html
#include <tuple>
#include <type_traits>
#include <cstdio>
int main(){ auto t = std::make_tuple(1, 'a'); printf("%d %d\n",
  (int)std::is_same<std::tuple_element<1, decltype(t)>::type, char>::value, std::get<0>(t)); return 0; }
