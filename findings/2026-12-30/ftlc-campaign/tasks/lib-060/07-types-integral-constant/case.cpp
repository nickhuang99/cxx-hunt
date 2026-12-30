#include <type_traits>
#include <iostream>
template<int N> struct Fac { static constexpr int value = N * Fac<N-1>::value; };
template<> struct Fac<0> { static constexpr int value = 1; };
int main() {
  std::integral_constant<int, 42> c;
  typedef std::integral_constant<bool, true> bt;
  int v = c;
  std::cout << c.value << " " << v << " " << bt::value << " " << Fac<5>::value << "\n";
  return (c.value == 42 && v == 42 && Fac<5>::value == 120) ? 0 : 1;
}
