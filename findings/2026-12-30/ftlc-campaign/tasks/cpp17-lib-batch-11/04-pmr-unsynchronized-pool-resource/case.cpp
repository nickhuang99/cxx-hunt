#include <memory_resource>
#include <cstdio>
#include <cstddef>
#include <cstdint>
struct CountRes : std::pmr::memory_resource {
  std::size_t up_alloc = 0, up_dealloc = 0, up_bytes = 0;
  void* do_allocate(std::size_t n, std::size_t a) override { ++up_alloc; up_bytes += n; return std::pmr::new_delete_resource()->allocate(n, a); }
  void do_deallocate(void* p, std::size_t n, std::size_t a) override { ++up_dealloc; std::pmr::new_delete_resource()->deallocate(p, n, a); }
  bool do_is_equal(const std::pmr::memory_resource& o) const noexcept override { return this == &o; }
};
int main(){
  CountRes up;
  std::pmr::unsynchronized_pool_resource ur(std::pmr::pool_options{8, 256}, &up);
  printf("upstream=%d\n", (int)(ur.upstream_resource() == &up));
  void* p[32];
  for (int i = 0; i < 32; ++i) { p[i] = ur.allocate(24, 8); if (reinterpret_cast<std::uintptr_t>(p[i]) % 8) printf("align_bad\n"); }
  std::size_t a1 = up.up_alloc;
  for (int i = 0; i < 32; ++i) ur.deallocate(p[i], 24, 8);
  for (int i = 0; i < 32; ++i) p[i] = ur.allocate(24, 8);
  printf("pool_reused=%d\n", (int)(up.up_alloc == a1));
  for (int i = 0; i < 32; ++i) ur.deallocate(p[i], 24, 8);
  std::size_t a2 = up.up_alloc;
  void* huge = ur.allocate(4096, 32);   // > largest_required_pool_block -> upstream directly
  printf("huge_upstream=%d aligned=%d\n", (int)(up.up_alloc > a2), (int)(reinterpret_cast<std::uintptr_t>(huge) % 32 == 0));
  ur.deallocate(huge, 4096, 32);
  std::size_t d0 = up.up_dealloc; ur.release();
  printf("release=%d\n", (int)(up.up_dealloc > d0));
  std::pmr::unsynchronized_pool_resource ur2;
  std::pmr::unsynchronized_pool_resource ur3(&up);
  std::pmr::unsynchronized_pool_resource ur4(std::pmr::pool_options{2, 64});
  printf("ctors=%d %d %d\n", (int)(ur2.allocate(8,8)!=nullptr), (int)(ur3.upstream_resource()==&up), (int)(ur4.options().largest_required_pool_block>=64));
  static_assert(noexcept(ur3.options()), "");
  return 0;
}
