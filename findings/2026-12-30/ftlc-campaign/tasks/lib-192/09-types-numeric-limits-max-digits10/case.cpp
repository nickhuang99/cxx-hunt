#include <limits>
#include <iostream>
int main() {
  std::cout << std::numeric_limits<double>::max_digits10 << " "
            << std::numeric_limits<float>::max_digits10 << "\n";
  return (std::numeric_limits<double>::max_digits10 >= 17) ? 0 : 1;
}
