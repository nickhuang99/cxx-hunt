#include <type_traits>
#include <iostream>
int main() {
  bool a = std::has_unique_object_representations<int>::value;
  bool b = std::has_unique_object_representations<float>::value;
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
