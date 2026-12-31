#include <limits>
#include <iostream>
int main() {
  double d = std::numeric_limits<double>::lowest();
  std::cout << (d < 0) << " " << (d <= std::numeric_limits<double>::min()) << "\n";
  return (d < 0 && d == -std::numeric_limits<double>::max()) ? 0 : 1;
}
