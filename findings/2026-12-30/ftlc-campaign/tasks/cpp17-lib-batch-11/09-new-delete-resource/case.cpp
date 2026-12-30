#include <memory_resource>
#include <memory>
#include <cstdio>
#include <cstddef>
#include <cstring>
int main(){
  // "new_delete_resource" page == std::pmr::new_delete_resource; test the global resource
  // pipeline: default resource == new_delete_resource, set/get round trip, aliasing.
  std::pmr::memory_resource* nd = std::pmr::new_delete_resource();
  std::pmr::memory_resource* saved = std::pmr::get_default_resource();
  printf("default_is_nd=%d\n", (int)(saved == nd));
  std::pmr::memory_resource* prev = std::pmr::set_default_resource(std::pmr::null_memory_resource());
  printf("set_returns_prev=%d\n", (int)(prev == nd));
  printf("get_is_null=%d\n", (int)(std::pmr::get_default_resource() == std::pmr::null_memory_resource()));
  std::pmr::set_default_resource(saved);
  char* p = static_cast<char*>(nd->allocate(100, 8));
  std::memset(p, 'A', 99); p[99] = 0;
  printf("usable=%d len=%zu\n", (int)(p[0] == 'A' && p[98] == 'A'), std::strlen(p));
  nd->deallocate(p, 100, 8);
  std::pmr::monotonic_buffer_resource m(std::pmr::get_default_resource());
  printf("up_default=%d %d\n", (int)(m.upstream_resource() == nd), (int)(m.allocate(8, 8) != nullptr));
  std::pmr::polymorphic_allocator<double> pa(nd);
  double* d = pa.allocate(2); pa.construct(d, 2.5); pa.construct(d + 1, -1.5);
  printf("pa %g %g equal=%d\n", d[0], d[1], (int)(pa.resource() == nd));
  pa.destroy(d); pa.destroy(d + 1); pa.deallocate(d, 2);
  return 0;
}
