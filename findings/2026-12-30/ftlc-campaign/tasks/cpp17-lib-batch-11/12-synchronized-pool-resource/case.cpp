#include <memory_resource>
#include <cstdio>
#include <cstddef>
#include <type_traits>
struct CountRes : std::pmr::memory_resource {
  std::size_t up_alloc = 0;
  void* do_allocate(std::size_t n, std::size_t a) override { ++up_alloc; return std::pmr::new_delete_resource()->allocate(n, a); }
  void do_deallocate(void* p, std::size_t n, std::size_t a) override { std::pmr::new_delete_resource()->deallocate(p, n, a); }
  bool do_is_equal(const std::pmr::memory_resource& o) const noexcept override { return this == &o; }
};
int main(){
  // cppreference ctor set: (1) default (2) explicit(memory_resource*) (3) explicit(const pool_options&)
  // (4) (opts, upstream) (5) (opts) ; plus non-copyable, virtual-dtor, do_is_equal identity semantics
  static_assert(!std::is_copy_constructible<std::pmr::synchronized_pool_resource>::value, "non-copyable");
  static_assert(!std::is_copy_assignable<std::pmr::synchronized_pool_resource>::value, "non-copy-assignable");
  static_assert(std::is_base_of<std::pmr::memory_resource, std::pmr::synchronized_pool_resource>::value, "derived");
  struct Sub : std::pmr::synchronized_pool_resource {};
  std::pmr::synchronized_pool_resource a;
  std::pmr::synchronized_pool_resource b(&a);
  printf("upstream_ptr=%d\n", (int)(b.upstream_resource() == &a));
  std::pmr::synchronized_pool_resource c(std::pmr::pool_options{3, 256});
  printf("opts_ctor=%d\n", (int)(c.options().largest_required_pool_block >= 256));
  CountRes up;
  std::pmr::synchronized_pool_resource d(std::pmr::pool_options{3, 256}, &up);
  void* p = d.allocate(32, 8);
  printf("eq_self=%d eq_other=%d\n", (int)d.is_equal(d), (int)d.is_equal(a));
  d.deallocate(p, 32, 8);
  std::pmr::memory_resource* base = &d;
  printf("poly=%d\n", (int)(base->is_equal(*base) && base->allocate(8, 8) != nullptr));
  // geometry: chunk sizes grow. Request many blocks and check upstream alloc count < number of allocations
  CountRes up2;
  std::pmr::synchronized_pool_resource e(std::pmr::pool_options{16, 512}, &up2);
  for (int i = 0; i < 64; ++i) (void)e.allocate(64, 8);
  printf("fewer_upstream_than_allocs=%d\n", (int)(up2.up_alloc < 64));
  return 0;
}
