#include <type_traits>
#include <iostream>
int main() {
  std::aligned_storage<sizeof(double), alignof(double)>::type buf;
  double* p = new (&buf) double(2.5);
  double v = *p;
  std::cout << v << " " << sizeof(buf) << "\n";
  return (v == 2.5 && sizeof(buf) >= sizeof(double)) ? 0 : 1;
}
