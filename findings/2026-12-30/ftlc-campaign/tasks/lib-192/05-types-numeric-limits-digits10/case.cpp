#include <limits>
#include <iostream>
int main() {
  std::cout << std::numeric_limits<double>::digits10 << " "
            << std::numeric_limits<float>::digits10 << " "
            << std::numeric_limits<int>::digits10 << "\n";
  return (std::numeric_limits<int>::digits10 == 9) ? 0 : 1;
}
