#include <memory>
#include <cstdio>
int main(){
  using T = std::allocator_traits<std::allocator<int>>;
  std::allocator<int> a;
  int* p = T::allocate(a, 4);
  p[0] = 9; p[3] = 4;
  printf("%d %d\n", p[0], p[3]);
  T::deallocate(a, p, 4);
  using S = std::allocator_traits<std::allocator<int>>::size_type;
  printf("%d\n", (int)(sizeof(S) == sizeof(std::size_t)));
}
