#include <limits>
#include <iostream>
int main() {
  int d = std::numeric_limits<int>::lowest();
  std::cout << (d < 0) << " " << (d == std::numeric_limits<int>::min()) << "\n";
  return (d == std::numeric_limits<int>::min()) ? 0 : 1;
}
