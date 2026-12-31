#include <cstddef>
#include <iostream>
int main() {
  std::size_t s = sizeof(int);
  std::cout << s << " " << static_cast<std::size_t>(-1) << "\n";
  return (s == 4 && static_cast<std::size_t>(-1) > 0) ? 0 : 1;
}
