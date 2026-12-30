#include <iostream>
// named requirement CopyAssignable
struct S { int v; S() : v(0) {} explicit S(int x) : v(x) {} S& operator=(const S& o) { v = o.v; return *this; } };
int main() {
  S a(1), b(2);
  a = b;
  std::cout << a.v << "\n";
  return a.v == 2 ? 0 : 1;
}
