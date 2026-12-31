#include <type_traits>
#include <iostream>
int main() {
  bool a = std::reference_converts_from_temporary<int&, int>::value;
  std::cout << a << "\n";
  return a ? 0 : 1;
}
