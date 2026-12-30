#include <functional>
#include <iostream>
int add(int a, int b) { return a + b; }
int main() {
  int x = 5;
  std::reference_wrapper<int> r(x);
  r.get() = 10;
  int& ref = r;
  ref += 1;
  int (*fp)(int, int) = add;
  auto bound = std::bind(std::ref(fp), 1, std::placeholders::_1);
  std::cout << x << " " << r.get() << " " << bound(2) << "\n";
  return (x == 11 && r.get() == 11 && bound(2) == 3) ? 0 : 1;
}
