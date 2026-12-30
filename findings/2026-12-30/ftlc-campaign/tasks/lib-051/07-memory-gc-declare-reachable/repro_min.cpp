#include <memory>
#include <iostream>
int main() {
  int x = 1;
  std::declare_reachable(&x);
  std::undeclare_reachable(&x);
  std::cout << "gc-ok\n";
  return 0;
}
