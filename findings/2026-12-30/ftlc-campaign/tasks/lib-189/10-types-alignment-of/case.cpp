#include <type_traits>
#include <iostream>
int main() {
  bool a = std::alignment_of<int>::value == alignof(int);
  bool b = std::alignment_of<double>::value == alignof(double);
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
