#include <typeinfo>
#include <iostream>
int main() {
  const std::type_info& a = typeid(int);
  std::size_t h = a.hash_code();
  std::cout << (h == typeid(int).hash_code()) << "\n";
  return h == typeid(int).hash_code() ? 0 : 1;
}
