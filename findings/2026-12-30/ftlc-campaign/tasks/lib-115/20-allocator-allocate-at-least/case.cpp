#include <memory>
#include <cstdio>
int main(){ std::allocator<int> a; auto r = a.allocate_at_least(3); r.ptr[2]=9;
  std::printf("%d %zu\n", r.ptr[2], r.count); a.deallocate(r.ptr, r.count); }
