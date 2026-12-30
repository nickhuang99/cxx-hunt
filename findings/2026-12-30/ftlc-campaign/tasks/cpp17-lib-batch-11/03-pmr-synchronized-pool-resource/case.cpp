#include <memory_resource>
#include <cstdio>
#include <cstddef>
struct CountRes : std::pmr::memory_resource {
  std::size_t up_alloc = 0, up_dealloc = 0, up_bytes = 0;
  void* do_allocate(std::size_t n, std::size_t a) override { ++up_alloc; up_bytes += n; return std::pmr::new_delete_resource()->allocate(n, a); }
  void do_deallocate(void* p, std::size_t n, std::size_t a) override { ++up_dealloc; std::pmr::new_delete_resource()->deallocate(p, n, a); }
  bool do_is_equal(const std::pmr::memory_resource& o) const noexcept override { return this == &o; }
};
int main(){
  CountRes up;
  std::pmr::synchronized_pool_resource sp(std::pmr::pool_options{4, 128}, &up);
  printf("upstream=%d\n", (int)(sp.upstream_resource() == &up));
  void* keep[16];
  for (int i = 0; i < 16; ++i) keep[i] = sp.allocate(16, 8);
  std::size_t up_after_first = up.up_alloc;
  for (int i = 0; i < 16; ++i) { sp.deallocate(keep[i], 16, 8); keep[i] = nullptr; }
  for (int i = 0; i < 16; ++i) keep[i] = sp.allocate(16, 8);
  printf("reuse_no_new_chunk=%d\n", (int)(up.up_alloc == up_after_first));
  for (int i = 0; i < 16; ++i) sp.deallocate(keep[i], 16, 8);
  std::pmr::pool_options o = sp.options();
  // [mem.res.pool.mem]/3: values returned may differ (zero replaced / rounded) -> compare booleans only
  printf("opts_pos=%d ge_req=%d\n", (int)(o.max_blocks_per_chunk > 0), (int)(o.largest_required_pool_block >= 128));
  void* big = sp.allocate(1024, 16); printf("over_threshold_direct=%d\n", (int)(up.up_alloc > up_after_first));
  sp.deallocate(big, 1024, 16);
  std::size_t d_before = up.up_dealloc;
  sp.release();
  printf("release_frees=%d\n", (int)(up.up_dealloc > d_before));
  std::pmr::synchronized_pool_resource sp2;  // default options + default upstream
  printf("default_ok=%d\n", (int)(sp2.allocate(8, 8) != nullptr));
  static_assert(sizeof(std::pmr::synchronized_pool_resource) > 0, "");
  return 0;
}
