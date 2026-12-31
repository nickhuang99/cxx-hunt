#include <functional>
#include <iostream>
int main() {
  int x = 5;
  auto r = std::ref(x);
  r.get() = 9;
  std::cout << x << "\n";
  return x == 9 ? 0 : 1;
}
