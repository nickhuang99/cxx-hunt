// FLAGS: -lm
#include <cfenv>
#include <iostream>
int main() {
  int old = std::fegetround();
  std::fesetround(FE_TOWARDZERO);
  volatile double a = 1.9, b = -0.5;
  double r = a + b;
  std::fesetround(old);
  std::cout << (std::fegetround() == old) << " " << (r == 1.4) << "\n";
  return (r == 1.4) ? 0 : 1;
}
