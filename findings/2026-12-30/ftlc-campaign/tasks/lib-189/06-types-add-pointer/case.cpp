#include <type_traits>
#include <iostream>
int main() {
  using P = std::add_pointer<int>::type;
  bool a = std::is_same<P, int*>::value;
  using Q = std::add_pointer<int&>::type;
  bool b = std::is_same<Q, int*>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
