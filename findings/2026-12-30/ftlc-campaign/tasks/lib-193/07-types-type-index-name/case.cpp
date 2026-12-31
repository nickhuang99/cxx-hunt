#include <typeindex>
#include <iostream>
#include <cstring>
int main() {
  std::type_index ti(typeid(int));
  const char* n = ti.name();
  std::cout << (n != 0 && std::strlen(n) > 0) << "\n";
  return (n != 0 && std::strlen(n) > 0) ? 0 : 1;
}
