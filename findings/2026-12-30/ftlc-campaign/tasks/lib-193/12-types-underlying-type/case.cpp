#include <typeinfo>
#include <iostream>
int main() {
  const std::type_info& a = typeid(int);
  const std::type_info& b = typeid(long);
  std::cout << (a != b) << " " << (b.hash_code() != 0) << "\n";
  return (a != b && b.hash_code() != 0) ? 0 : 1;
}
