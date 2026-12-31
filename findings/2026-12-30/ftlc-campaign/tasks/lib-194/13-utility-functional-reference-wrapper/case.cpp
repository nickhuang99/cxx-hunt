#include <functional>
#include <iostream>
int main() {
  int x = 3;
  std::reference_wrapper<int> w(x);
  w.get() += 4;
  bool same = &w.get() == &x;
  std::cout << x << " " << same << "\n";
  return (x == 7 && same) ? 0 : 1;
}
