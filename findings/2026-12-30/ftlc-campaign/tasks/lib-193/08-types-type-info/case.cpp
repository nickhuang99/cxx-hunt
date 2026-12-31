#include <typeinfo>
#include <cstring>
#include <iostream>
int main() {
  int x = 0;
  const std::type_info& ti = typeid(x);
  std::cout << (std::strlen(ti.name()) > 0) << " " << (ti == typeid(int)) << "\n";
  return ti == typeid(int) ? 0 : 1;
}
