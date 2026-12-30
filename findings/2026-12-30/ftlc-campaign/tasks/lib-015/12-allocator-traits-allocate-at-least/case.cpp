#include <memory>
#include <cstdio>
int main(){
  std::allocator<int> a;
  auto r = std::allocator_traits<std::allocator<int>>::allocate_at_least(a, 5);
  printf("%d %d\n", (int)(r.ptr != nullptr), (int)(r.count >= 5));
  std::allocator_traits<std::allocator<int>>::deallocate(a, r.ptr, r.count);
}
