#include <cstddef>
#include <iostream>
int main() {
  ptrdiff_t d = 5 - 10;
  std::cout << d << " " << sizeof(ptrdiff_t) << "\n";
  return (d == -5 && sizeof(ptrdiff_t) == sizeof(void*)) ? 0 : 1;
}
