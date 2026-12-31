#include <functional>
#include <memory>
#include <type_traits>
#include <iostream>
int main() {
  bool v = std::uses_allocator<std::function<int()>, std::allocator<char>>::value;
  std::cout << v << "\n";
  return v ? 0 : 1;
}
