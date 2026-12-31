#include <typeinfo>
#include <iostream>
int main() {
  int i = 0;
  const std::type_info& ti = typeid(i);
  std::cout << (ti == typeid(int)) << "\n";
  return ti == typeid(int) ? 0 : 1;
}
