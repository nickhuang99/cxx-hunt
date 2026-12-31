#include <cstdlib>
#include <iostream>
int main() {
  double d = std::atof("2.5e1xyz");
  std::cout << d << "\n";
  return d == 25.0 ? 0 : 1;
}
