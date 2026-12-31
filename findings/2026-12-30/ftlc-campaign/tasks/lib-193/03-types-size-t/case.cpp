#include <cstddef>
#include <iostream>
int main() {
  std::size_t a = sizeof(long);
  std::size_t b = sizeof(void*);
  std::cout << a << " " << b << "\n";
  return (a == 8 && b == 8) ? 0 : 1;
}
