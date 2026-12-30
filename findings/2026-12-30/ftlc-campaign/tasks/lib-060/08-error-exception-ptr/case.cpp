#include <exception>
#include <iostream>
int main() {
  std::exception_ptr ep;
  std::exception_ptr ep2 = std::make_exception_ptr(42);
  std::cout << (ep == nullptr) << " " << (bool)ep2 << "\n";
  return (ep == nullptr && (bool)ep2) ? 0 : 1;
}
