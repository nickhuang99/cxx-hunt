#include <tuple>
#include <iostream>
int main() {
  using T = std::tuple<int, char>;
  bool a = std::tuple_size<T>::value == 2;
  std::cout << a << "\n";
  return a ? 0 : 1;
}
