#include <memory>
#include <cstdio>
int main(){
  std::allocator<int> a;
  std::allocation_result<int*> r = a.allocate_at_least(7);
  printf("%d %d\n", (int)(r.ptr != nullptr), (int)(r.count >= 7));
  a.deallocate(r.ptr, r.count);
}
