#include <typeindex>
#include <typeinfo>
#include <unordered_map>
#include <iostream>
int main() {
  std::unordered_map<std::type_index, int> m;
  m[std::type_index(typeid(int))] = 1;
  m[std::type_index(typeid(double))] = 2;
  std::cout << m[std::type_index(typeid(int))] << m[std::type_index(typeid(double))] << "\n";
  return m.size() == 2 ? 0 : 1;
}
