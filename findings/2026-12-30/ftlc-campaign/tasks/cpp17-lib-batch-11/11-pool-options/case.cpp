#include <memory_resource>
#include <cstdio>
#include <cstddef>
struct CountRes : std::pmr::memory_resource {
  std::size_t up_alloc = 0, up_bytes = 0;
  void* do_allocate(std::size_t n, std::size_t a) override { ++up_alloc; up_bytes += n; return std::pmr::new_delete_resource()->allocate(n, a); }
  void do_deallocate(void* p, std::size_t n, std::size_t a) override { std::pmr::new_delete_resource()->deallocate(p, n, a); }
  bool do_is_equal(const std::pmr::memory_resource& o) const noexcept override { return this == &o; }
};
int main(){
  // zero-valued options docs: "values of zero will be replaced with implementation-defined defaults"
  CountRes up;
  std::pmr::unsynchronized_pool_resource r0(std::pmr::pool_options{}, &up);
  std::pmr::pool_options o0 = r0.options();
  printf("zero_replaced=%d %d\n", (int)(o0.max_blocks_per_chunk > 0), (int)(o0.largest_required_pool_block > 0));
  // explicit non-zero values must be honoured (>= requested, may round up)
  CountRes up2;
  std::pmr::unsynchronized_pool_resource r1(std::pmr::pool_options{2, 1024}, &up2);
  std::pmr::pool_options o1 = r1.options();
  printf("honoured=%d %d\n", (int)(o1.max_blocks_per_chunk >= 1 && o1.max_blocks_per_chunk <= 2), (int)(o1.largest_required_pool_block >= 1024));
  // max_blocks_per_chunk semantics: at most N blocks per upstream chunk
  CountRes up3;
  std::pmr::unsynchronized_pool_resource r2(std::pmr::pool_options{2, 1024}, &up3);
  for (int i = 0; i < 16; ++i) (void)r2.allocate(16, 8);
  printf("chunks_ge_8=%d\n", (int)(up3.up_alloc >= 8));
  // largest_required_pool_block: bigger requests go straight upstream
  CountRes up4;
  std::pmr::unsynchronized_pool_resource r3(std::pmr::pool_options{4, 64}, &up4);
  void* big = r3.allocate(65, 8);
  printf("over_threshold=%d %d\n", (int)(up4.up_alloc >= 1 && up4.up_bytes >= 65), (int)(big != nullptr));
  return 0;
}
