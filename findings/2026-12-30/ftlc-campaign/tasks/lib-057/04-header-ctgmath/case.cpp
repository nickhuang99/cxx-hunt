// FLAGS: -lm
#include <ctgmath>
#include <cmath>
#include <iostream>
int main() {
  double x = std::sin(0.0) + std::cos(0.0);
  std::cout << x << "\n";
  return 0;
}
