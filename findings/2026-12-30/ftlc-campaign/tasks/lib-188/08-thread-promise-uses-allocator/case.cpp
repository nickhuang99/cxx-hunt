#include <future>
#include <memory>
#include <type_traits>
#include <iostream>
int main() {
  bool v = std::uses_allocator<std::promise<int>, std::allocator<int>>::value;
  std::cout << v << "\n";
  return 0;
}
