#include <type_traits>
#include <iostream>
struct alignas(16) A { char c; };
int main() {
  bool a = std::alignment_of<A>::value == 16;
  bool b = std::alignment_of<char>::value == 1;
  bool c = std::alignment_of<A>::value == alignof(A);
  std::cout << a << b << c << "\n";
  return (a && b && c) ? 0 : 1;
}
