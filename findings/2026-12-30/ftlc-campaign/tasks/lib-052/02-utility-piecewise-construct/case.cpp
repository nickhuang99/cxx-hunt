#include <utility>
#include <tuple>
#include <iostream>
struct P { int a; double b; P(int x, double y) : a(x), b(y) {} };
int main() {
  std::pair<int, P> p(std::piecewise_construct, std::forward_as_tuple(7), std::forward_as_tuple(1, 2.5));
  std::cout << p.first << " " << p.second.a << " " << p.second.b << "\n";
  return (p.first == 7 && p.second.a == 1) ? 0 : 1;
}
