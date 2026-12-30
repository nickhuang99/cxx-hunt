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
  std::pmr::monotonic_buffer_resource mb(64, &up);
  printf("upstream=%d\n", (int)(mb.upstream_resource() == &up));
  void* a = mb.allocate(16, 8);
  std::size_t a0 = up.up_alloc;
  void* b = mb.allocate(16, 8);          // fits in the 64-byte initial buffer
  printf("from_initial_buffer=%d\n", (int)(up.up_alloc == a0));
  void* c = mb.allocate(512, 16);        // exceeds it -> upstream chunk
  printf("grew=%d aligned=%d\n", (int)(up.up_alloc > a0), (int)(reinterpret_cast<std::uintptr_t>(c) % 16 == 0));
  std::size_t d0 = up.up_dealloc;
  mb.release();
  printf("release_returns_to_up=%d\n", (int)(up.up_dealloc > d0));
  void* d = mb.allocate(32, 8);
  printf("usable_after_release=%d\n", (int)(d != nullptr));
  char local[128];
  std::pmr::monotonic_buffer_resource m2(local, sizeof local, std::pmr::null_memory_resource());
  void* x = m2.allocate(64, 8); void* y = m2.allocate(32, 8);
  printf("inbuffer=%d %d\n", (int)(x >= (void*)local && x < (void*)(local + 128)), (int)(y >= (void*)local && y < (void*)(local + 128)));
  bool threw = false; try { (void)m2.allocate(1024, 8); } catch (const std::bad_alloc&) { threw = true; }
  printf("overflow_throws=%d\n", (int)threw);
  std::pmr::monotonic_buffer_resource m3;
  printf("default_ok=%d\n", (int)(m3.allocate(8, 8) != nullptr));
  return 0;
}
