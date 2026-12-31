#include <typeindex>
#include <functional>
#include <iostream>
int main() {
  std::type_index ti(typeid(int));
  std::size_t h = std::hash<std::type_index>()(ti);
  std::cout << (h == std::hash<std::type_index>()(std::type_index(typeid(int)))) << "\n";
  return h == std::hash<std::type_index>()(std::type_index(typeid(int))) ? 0 : 1;
}
