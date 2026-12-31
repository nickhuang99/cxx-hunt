#include <typeindex>
#include <iostream>
int main() {
  std::type_index a(typeid(int));
  std::type_index b(typeid(double));
  std::cout << (a != b) << " " << (a == std::type_index(typeid(int))) << "\n";
  return (a != b) ? 0 : 1;
}
