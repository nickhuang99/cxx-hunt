#include <type_traits>
#include <iostream>
struct Base {}; struct Derived : Base {}; struct Other {};
int main() {
  std::cout << std::is_base_of<Base, Derived>::value << std::is_base_of<Base, Other>::value << "\n";
  return (std::is_base_of<Base, Derived>::value && !std::is_base_of<Base, Other>::value) ? 0 : 1;
}
