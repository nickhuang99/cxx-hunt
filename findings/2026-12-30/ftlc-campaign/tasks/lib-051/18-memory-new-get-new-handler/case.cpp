#include <new>
#include <iostream>
int main() {
  std::new_handler old = std::set_new_handler(nullptr);
  std::new_handler cur = std::get_new_handler();
  std::cout << (cur == nullptr) << "\n";
  std::set_new_handler(old);
  return cur == nullptr ? 0 : 1;
}
