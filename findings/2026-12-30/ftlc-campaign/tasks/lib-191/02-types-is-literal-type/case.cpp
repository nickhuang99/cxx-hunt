#include <type_traits>
#include <iostream>
struct L { };
int main() {
  bool a = std::is_literal_type<int>::value;
  bool b = std::is_literal_type<L>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
