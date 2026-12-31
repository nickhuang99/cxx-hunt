#include <memory>
#include <cstdio>
int main(){ std::allocator<double> a; auto r = a.allocate_at_least(5);
  std::printf("%d %d\n", (int)(r.ptr!=nullptr), (int)(r.count>=5)); a.deallocate(r.ptr, r.count); }
