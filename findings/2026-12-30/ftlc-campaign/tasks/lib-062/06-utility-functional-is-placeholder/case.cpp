#include <functional>
#include <iostream>
struct S { int m; };
int main() {
  using P1 = std::is_placeholder<std::decay<decltype(std::placeholders::_1)>::type>;
  using PB = std::is_placeholder<std::decay<decltype(std::placeholders::_2)>::type>;
  using N = std::is_placeholder<int>;
  bool ok = P1::value == 1 && PB::value == 2 && N::value == 0;
  std::cout << P1::value << PB::value << N::value << "\n";
  return ok ? 0 : 1;
}
