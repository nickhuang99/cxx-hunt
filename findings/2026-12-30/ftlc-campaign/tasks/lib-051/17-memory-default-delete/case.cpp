#include <memory>
#include <iostream>
struct D { void operator()(int* p) const { delete p; } };
int main() {
  std::unique_ptr<int, D> p(new int(5));
  std::default_delete<int> d;
  int* raw = new int(9);
  d(raw);
  std::cout << *p << "\n";
  return *p == 5 ? 0 : 1;
}
