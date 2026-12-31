#include <functional>
#include <iostream>
struct S { int base; int add(int x) const { return base + x; } };
int main() {
  S s{10};
  auto m = std::mem_fn(&S::add);
  std::cout << m(s, 5) << "\n";
  return m(s, 5) == 15 ? 0 : 1;
}
