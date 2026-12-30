// cpp23-lib-batch-17 / tuple_element<pair> (P2165R4 [pair.astuple] utility/pair/tuple element)
#include <utility>
#include <string>
#include <type_traits>
#include <cstdio>
int main() {
  using P = std::pair<int, std::string>;
  static_assert(std::is_same_v<std::tuple_element_t<0, P>, int>);
  static_assert(std::is_same_v<std::tuple_element_t<1, P>, std::string>);
  static_assert(std::tuple_size_v<P> == 2);
  // P2165R4: tuple_element for std::pair with cv/ref qualification of the pair itself
  static_assert(std::is_same_v<std::tuple_element_t<0, const P>, const int>);
  static_assert(std::is_same_v<std::tuple_element_t<0, const volatile P>, const volatile int>);
  // structured binding (tuple protocol)
  P p{1, "x"};
  auto& [a, b] = p;
  a = 5; b = "y";
  std::printf("a=%d b=%s\n", a, b.c_str());
}
