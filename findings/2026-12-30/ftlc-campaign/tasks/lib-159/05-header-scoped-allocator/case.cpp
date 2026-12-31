#include <scoped_allocator>
#include <vector>
#include <cstdio>
int main(){
  using A = std::scoped_allocator_adaptor<std::allocator<int>>;
  A a;
  int* p = a.allocate(2); p[0] = 7; std::printf("%d outer_ok=%d\n", p[0], (int)(a.outer_allocator().allocate(1) != nullptr));
}
