// C++ named requirement: AllocatorAwareContainer (C++11) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/AllocatorAwareContainer.html
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; auto a = v.get_allocator(); int* p = a.allocate(1); a.deallocate(p, 1);
  printf("%d\n", (int)v.size()); return 0; }
