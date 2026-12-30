#include <utility>
#include <iostream>
// named requirement: CopyAssignable / DefaultConstructible via std::swap fallback
struct S { int v; S() : v(0) {} S(int x) : v(x) {} S& operator=(const S&) = default; };
int main() {
  S a(1), b(2);
  std::swap(a, b);
  std::cout << a.v << b.v << "\n";
  return (a.v == 2 && b.v == 1) ? 0 : 1;
}
