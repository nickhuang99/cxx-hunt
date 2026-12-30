// std::tuple_element (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/tuple_element.html
#include <tuple>
#include <type_traits>
#include <cstdio>
int main(){ using T = std::tuple<int, double, char>;
  printf("%d %d\n", (int)std::is_same<std::tuple_element<1, T>::type, double>::value,
    (int)std::is_same<std::tuple_element_t<2, T>, char>::value); return 0; }
