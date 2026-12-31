#include <type_traits>
#include <iostream>
template <bool B, class T, class F> struct pick { using type = T; };
template <class T, class F> struct pick<false, T, F> { using type = F; };
int main() {
  using A = std::conditional<sizeof(int) == 4, int, long>::type;
  bool a = std::is_same<A, int>::value;
  bool b = std::is_same<std::conditional<false, int, char>::type, char>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
