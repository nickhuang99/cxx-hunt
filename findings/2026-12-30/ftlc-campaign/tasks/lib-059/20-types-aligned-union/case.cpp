#include <type_traits>
#include <iostream>
int main() {
  std::aligned_union<0, char, double>::type u;
  double* p = new (&u) double(1.5);
  std::cout << *p << " " << alignof(decltype(u)) << "\n";
  return (*p == 1.5) ? 0 : 1;
}
