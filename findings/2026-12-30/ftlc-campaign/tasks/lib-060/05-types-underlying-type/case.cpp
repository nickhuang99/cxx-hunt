#include <type_traits>
#include <iostream>
enum class E : unsigned char { A, B };
enum class F : int { X };
int main() {
  bool a = std::is_same<std::underlying_type<E>::type, unsigned char>::value;
  bool b = std::is_same<std::underlying_type<F>::type, int>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
