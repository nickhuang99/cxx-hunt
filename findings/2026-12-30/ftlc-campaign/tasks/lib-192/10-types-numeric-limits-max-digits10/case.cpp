#include <limits>
#include <iostream>
int main() {
  std::cout << std::numeric_limits<long>::max_digits10 << " "
            << std::numeric_limits<int>::max_digits10 << "\n";
  return (std::numeric_limits<int>::max_digits10 >= 11) ? 0 : 1;
}
