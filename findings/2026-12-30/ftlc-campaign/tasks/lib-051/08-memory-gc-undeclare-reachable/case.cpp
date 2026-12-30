#include <memory>
#include <iostream>
int main() {
  int x = 2;
  std::declare_reachable(&x);
  std::undeclare_reachable(&x);
  std::cout << x << "\n";
  return x == 2 ? 0 : 1;
}
