#include <exception>
#include <iostream>
struct E : std::nested_exception { E() = default; };
int main() {
  E e;
  std::exception_ptr p = e.nested_ptr();
  bool ok = (p == nullptr);
  std::cout << ok << "\n";
  return ok ? 0 : 1;
}
