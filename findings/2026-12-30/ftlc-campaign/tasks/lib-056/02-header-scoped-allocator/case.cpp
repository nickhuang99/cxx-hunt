#include <scoped_allocator>
#include <vector>
#include <string>
#include <iostream>
int main() {
  using A = std::scoped_allocator_adaptor<std::allocator<int>>;
  A a;
  int* p = a.allocate(2);
  a.construct(p, 5);
  int v = *p;
  a.destroy(p);
  a.deallocate(p, 2);
  std::cout << v << "\n";
  return v == 5 ? 0 : 1;
}
