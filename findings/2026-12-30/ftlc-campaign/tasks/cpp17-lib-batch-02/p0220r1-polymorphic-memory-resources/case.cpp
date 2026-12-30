// P0220R1 — polymorphic memory resources (std::pmr)
// ISO: [mem.res]; cppreference memory/memory_resource.html, memory/monotonic_buffer_resource.html
#include <memory_resource>
#include <vector>
#include <string>
#include <cstddef>
#include <cstdio>
#include <new>
struct counting : std::pmr::memory_resource {
  std::size_t allocs = 0, deallocs = 0;
  void* do_allocate(std::size_t b, std::size_t a) override { ++allocs; return std::pmr::new_delete_resource()->allocate(b, a); }
  void do_deallocate(void* p, std::size_t b, std::size_t a) override { ++deallocs; std::pmr::new_delete_resource()->deallocate(p, b, a); }
  bool do_is_equal(const std::pmr::memory_resource& o) const noexcept override { return this == &o; }
};
int main(){
  alignas(64) std::byte buf[256];
  std::pmr::monotonic_buffer_resource mbr(buf, sizeof buf);
  counting c;
  { std::pmr::vector<int> v{&c}; v.assign(100, 7); }
  std::pmr::string s("hello", &mbr);
  std::pmr::vector<int> v2{&mbr}; v2.assign(5, 3);
  std::printf("counted=%d %d s=%s v2=%d\n", (int)(c.allocs >= 1), (int)(c.deallocs >= 1), s.c_str(), v2[4]);
  std::printf("eq=%d neq=%d\n", (int)std::pmr::new_delete_resource()->is_equal(*std::pmr::new_delete_resource()),
              (int)std::pmr::null_memory_resource()->is_equal(*std::pmr::new_delete_resource()));
  std::pmr::unsynchronized_pool_resource upr;
  std::pmr::synchronized_pool_resource spr;
  std::pmr::vector<int> vp{&upr}; vp.assign(10, 1);
  std::pmr::vector<int> vs{&spr}; vs.assign(10, 2);
  std::printf("pool=%d %d\n", vp[0], vs[0]);
  bool threw = false;
  try { (void)std::pmr::null_memory_resource()->allocate(16); } catch (const std::bad_alloc&) { threw = true; }
  std::printf("null_throws=%d\n", (int)threw);
  auto old = std::pmr::set_default_resource(&c);
  std::printf("default_set=%d\n", (int)(std::pmr::get_default_resource() == &c));
  std::pmr::set_default_resource(old);
  return 0;
}
