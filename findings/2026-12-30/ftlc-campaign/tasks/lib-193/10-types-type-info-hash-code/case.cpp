#include <typeinfo>
#include <iostream>
int main() {
  const std::type_info& a = typeid(int);
  const std::type_info& b = typeid(double);
  std::cout << (a != b) << "\n";
  return a != b ? 0 : 1;
}
