#include <memory>
#include <iostream>
struct S { int v; };
int main() {
  S s{4};
  S* p = std::addressof(s);
  int S::* m = &S::v;
  std::cout << (p->*m) << " " << (p == &s) << "\n";
  return ((p->*m) == 4 && p == &s) ? 0 : 1;
}
