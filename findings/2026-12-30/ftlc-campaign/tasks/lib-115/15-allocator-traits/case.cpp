#include <memory>
#include <cstdio>
int main(){ using T = std::allocator_traits<std::allocator<int>>;
  auto a = std::allocator<int>{}; int* p = T::allocate(a, 3);
  T::construct(a, p, 42); std::printf("%d %d\n", *p, (int)std::is_same_v<T::value_type,int>); T::deallocate(a, p, 3); }
