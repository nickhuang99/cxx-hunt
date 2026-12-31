#include <memory>
#include <cstdio>
int main(){ std::allocator<int> a; using T = std::allocator_traits<std::allocator<int>>;
  auto r = T::allocate_at_least(a, 4);
  std::printf("%d %zu\n", (int)(r.ptr!=nullptr), r.count); std::allocator_traits<std::allocator<int>>::deallocate(a, r.ptr, r.count); }
