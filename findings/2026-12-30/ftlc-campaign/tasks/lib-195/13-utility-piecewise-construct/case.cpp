#include <utility>
#include <tuple>
#include <iostream>
struct S { int a; int b; S(int x, int y) : a(x), b(y) {} };
int main() {
  std::pair<S, int> p(std::piecewise_construct, std::forward_as_tuple(1, 2), std::forward_as_tuple(3));
  std::cout << p.first.a << p.first.b << p.second << "\n";
  return (p.first.a == 1 && p.first.b == 2 && p.second == 3) ? 0 : 1;
}
