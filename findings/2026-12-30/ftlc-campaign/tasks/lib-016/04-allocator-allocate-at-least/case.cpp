#include <memory>
#include <cstdio>
int main(){
  std::allocator<int> a;
  auto r = a.allocate_at_least(10);
  printf("%d %d\n", (int)(r.ptr != nullptr), (int)(r.count >= 10));
  for (std::size_t i = 0; i < r.count; ++i) r.ptr[i] = (int)i;
  printf("%d\n", r.ptr[3]);
  a.deallocate(r.ptr, r.count);
}
