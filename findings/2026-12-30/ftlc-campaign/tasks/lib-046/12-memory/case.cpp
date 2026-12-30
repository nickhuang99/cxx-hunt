// Memory management library (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory.html
#include <memory>
#include <cstdio>
int main(){ std::allocator<int> a; int* p = a.allocate(1); a.construct(p, 9); int v = *p;
  a.destroy(p); a.deallocate(p, 1); int x = 5;
  printf("%d %d\n", v, (int)(std::addressof(x) == &x)); return 0; }
