#include <ratio>
#include <iostream>
int main() {
  using R = std::ratio<2, 4>;
  std::cout << R::num << "/" << R::den << "\n";
  using S = std::ratio_add<std::ratio<1, 2>, std::ratio<1, 3>>;
  std::cout << S::num << "/" << S::den << "\n";
  return (R::num == 1 && R::den == 2 && S::num == 5 && S::den == 6) ? 0 : 1;
}
