#include <cstdlib>
#include <iostream>
int main() {
  int v = std::atoi("  -42xyz");
  std::cout << v << "\n";
  return v == -42 ? 0 : 1;
}
