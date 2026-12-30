#include <memory_resource>
#include <cstdio>
#include <cstddef>
struct OtherRes : std::pmr::memory_resource {
  void* do_allocate(std::size_t, std::size_t) override { return nullptr; }
  void do_deallocate(void*, std::size_t, std::size_t) override {}
  bool do_is_equal(const std::pmr::memory_resource& o) const noexcept override { return this == &o; }
};
int main(){
  std::pmr::memory_resource* nl = std::pmr::null_memory_resource();
  std::pmr::memory_resource* nl2 = std::pmr::null_memory_resource();
  printf("singleton=%d\n", (int)(nl == nl2));
  for (std::size_t sz : {0u, 1u, 16u, 4096u}) {
    bool threw = false;
    try { (void)nl->allocate(sz, 8); } catch (const std::bad_alloc&) { threw = true; }
    printf("sz=%zu throws=%d\n", sz, (int)threw);
  }
  OtherRes o;
  printf("eq %d %d %d\n", (int)nl->is_equal(*nl), (int)nl->is_equal(o), (int)o.is_equal(*nl));
  nl->deallocate(nullptr, 8, 8);   // must be a no-op
  char buf[64];
  std::pmr::monotonic_buffer_resource mbr(buf, sizeof buf, nl);
  std::pmr::monotonic_buffer_resource mbr2(8, nl);
  bool cap = false; try { (void)mbr2.allocate(64, 8); } catch (const std::bad_alloc&) { cap = true; }
  printf("pool_with_null_upstream_throws=%d inbuf=%d\n", (int)cap, (int)(mbr.allocate(32,8) != nullptr));
  static_assert(noexcept(std::pmr::null_memory_resource()), "noexcept");
  return 0;
}
