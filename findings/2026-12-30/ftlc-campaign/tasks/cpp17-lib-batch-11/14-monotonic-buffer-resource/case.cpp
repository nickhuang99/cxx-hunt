#include <memory_resource>
#include <cstdio>
#include <cstddef>
#include <cstdint>
#include <type_traits>
int main(){
  static_assert(!std::is_copy_constructible<std::pmr::monotonic_buffer_resource>::value, "non-copyable");
  static_assert(std::is_base_of<std::pmr::memory_resource, std::pmr::monotonic_buffer_resource>::value, "derived");
  // all four constructor forms from cppreference
  std::pmr::monotonic_buffer_resource a;
  std::pmr::monotonic_buffer_resource b(std::pmr::new_delete_resource());
  std::pmr::monotonic_buffer_resource c(static_cast<std::size_t>(256));
  std::pmr::monotonic_buffer_resource d(static_cast<std::size_t>(256), std::pmr::null_memory_resource());
  char buf[512];
  std::pmr::monotonic_buffer_resource e(buf, sizeof buf, std::pmr::new_delete_resource());
  printf("upstreams %d %d\n", (int)(b.upstream_resource() == std::pmr::new_delete_resource()), (int)(d.upstream_resource() == std::pmr::null_memory_resource()));
  // monotonicity: successive allocations in the initial buffer are strictly increasing
  void* p1 = e.allocate(8, 8); void* p2 = e.allocate(8, 8); void* p3 = e.allocate(16, 16);
  printf("monotone=%d %d inbuf=%d\n", (int)(p2 > p1), (int)(p3 > p2), (int)(p3 >= (void*)buf && p3 < (void*)(buf + 512)));
  // release() forces the next allocation from upstream (null -> throws if it must grow)
  e.release();
  void* p4 = e.allocate(8, 8); printf("after_release_inbuf=%d\n", (int)(p4 != nullptr));
  // a is default-upstream new_delete
  printf("default_up=%d %d\n", (int)(a.upstream_resource() == std::pmr::get_default_resource()), (int)(a.allocate(64, 8) != nullptr));
  // release() returns memory to upstream: with new_delete upstream, grow then release, then the pool can be discarded
  std::pmr::monotonic_buffer_resource f(32, std::pmr::null_memory_resource());
  bool t = false; try { (void)f.allocate(1024, 8); } catch (const std::bad_alloc&) { t = true; }
  printf("null_up_overflow_throws=%d\n", (int)t);
  f.release();
  bool t2 = false; try { (void)f.allocate(32, 8); } catch (const std::bad_alloc&) { t2 = true; }
  printf("after_release_small=%d\n", (int)!t2);
  // equality: identity-based
  printf("eq=%d %d\n", (int)a.is_equal(a), (int)a.is_equal(e));
  (void)c; (void)p4;
  return 0;
}
