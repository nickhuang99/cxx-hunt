#include <memory>
#include <cstdio>
int main(){ std::allocator<int> a; int* p = a.allocate(2); p[1]=7;
  std::printf("%d\n", p[1]); a.deallocate(p, 2); }
