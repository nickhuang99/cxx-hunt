#include <type_traits>
#include <iostream>
enum E : unsigned char { A = 1 };
int main() {
  using U = std::underlying_type<E>::type;
  bool a = std::is_same<U, unsigned char>::value;
  std::cout << a << " " << sizeof(U) << "\n";
  return a ? 0 : 1;
}
