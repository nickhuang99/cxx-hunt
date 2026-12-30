#include <memory_resource>
#include <cstdio>
// P2875R4: undeprecate std::polymorphic_allocator::destroy
int main() {
  std::pmr::polymorphic_allocator<int> p;
  int* q = p.allocate(1);
  p.construct(q, 7);
  printf("%d\n", *q);
  p.destroy(q);                                   // must compile with no deprecation diagnostic
  p.deallocate(q, 1);
  return 0;
}
