#include <memory>
#include <cstdio>
int main(){ std::allocator<int> a; using T = std::allocator_traits<std::allocator<int>>;
  int* p = T::allocate(a, 4); p[0]=1; p[3]=4;
  std::printf("%d %d\n", p[0], p[3]); T::deallocate(a, p, 4); }
