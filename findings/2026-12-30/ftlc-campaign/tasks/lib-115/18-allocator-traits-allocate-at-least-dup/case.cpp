#include <memory>
#include <cstdio>
int main(){ std::allocator<int> a; using T = std::allocator_traits<std::allocator<int>>;
  auto r = T::allocate_at_least(a, 1); r.ptr[0] = 5;
  std::printf("%d %d\n", r.ptr[0], (int)(r.count >= 1));
  T::deallocate(a, r.ptr, r.count); }
