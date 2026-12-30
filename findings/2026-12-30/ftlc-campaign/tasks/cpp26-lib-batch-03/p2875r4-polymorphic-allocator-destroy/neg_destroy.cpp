#include <memory_resource>
#include <cstdio>
int main(){ std::pmr::polymorphic_allocator<int> p; int* q=p.allocate(1); p.construct(q,7); printf("%d\n",*q); p.destroy(q); p.deallocate(q,1); return 0; }
