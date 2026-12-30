#include <memory_resource>
#include <cstdio>
#include <cstddef>
#include <type_traits>
#include <vector>
int main(){
  static_assert(!std::is_copy_constructible<std::pmr::unsynchronized_pool_resource>::value, "non-copyable");
  static_assert(std::is_base_of<std::pmr::memory_resource, std::pmr::unsynchronized_pool_resource>::value, "derived");
  // destructor must free all memory even when deallocate was not called (no crash / sanitizer-free path)
  {
    std::pmr::unsynchronized_pool_resource r;
    for (int i = 0; i < 100; ++i) (void)r.allocate(8 + (i % 32), 8);
  }
  printf("dtor_ok=1\n");
  // nested usage: pmr::vector with the pool resource, growing past the pool chunk
  std::pmr::unsynchronized_pool_resource r2(std::pmr::pool_options{2, 512});
  std::pmr::vector<int> v(&r2);
  for (int i = 0; i < 500; ++i) v.push_back(i * 2);
  printf("vec %zu %d %d\n", v.size(), v.front(), v.back());
  // do_allocate(0) allowed; alignment up to max_align
  void* z = r2.allocate(0, 8); printf("zero=%d\n", (int)(z != nullptr));
  r2.deallocate(z, 0, 8);
  void* al = r2.allocate(16, 64); printf("align64=%d\n", (int)(reinterpret_cast<unsigned long>(al) % 64 == 0));
  r2.deallocate(al, 16, 64);
  // deallocate after move? pool resources are non-movable; is_equal identity
  printf("eq=%d %d\n", (int)r2.is_equal(r2), (int)r2.is_equal(*std::pmr::new_delete_resource()));
  return 0;
}
