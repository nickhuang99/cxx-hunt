#include <limits>
#include <iostream>
int main() {
  std::cout << std::numeric_limits<int>::min() << " " << std::numeric_limits<double>::min() << "\n";
  return std::numeric_limits<int>::min() < 0 ? 0 : 1;
}
