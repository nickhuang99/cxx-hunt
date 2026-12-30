#include <memory>
#include <vector>
#include <iostream>
int main() {
  using T = std::allocator_traits<std::allocator<int>>;
  static_assert(T::is_always_equal::value == true, "always equal");
  std::vector<int> v;
  T::allocator_type a;
  int* p = T::allocate(a, 4);
  T::construct(a, p, 42);
  int x = *p;
  T::destroy(a, p);
  T::deallocate(a, p, 4);
  std::cout << x << "\n";
  return x == 42 ? 0 : 1;
}
