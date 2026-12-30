#include <memory_resource>
#include <cstdio>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>
struct OtherRes : std::pmr::memory_resource {
  void* do_allocate(std::size_t n, std::size_t a) override { return std::pmr::new_delete_resource()->allocate(n, a); }
  void do_deallocate(void* p, std::size_t n, std::size_t a) override { std::pmr::new_delete_resource()->deallocate(p, n, a); }
  bool do_is_equal(const std::pmr::memory_resource& o) const noexcept override { return this == &o; }
};
int main(){
  std::pmr::memory_resource* nd = std::pmr::new_delete_resource();
  std::pmr::memory_resource* nd2 = std::pmr::new_delete_resource();
  printf("singleton=%d\n", (int)(nd == nd2));
  int bad_align = 0, unusable = 0;
  for (std::size_t sz : {1u, 16u, 64u, 4096u}) for (std::size_t al : {1u, 8u, 16u, 64u}) {
    void* p = nd->allocate(sz, al);
    if (reinterpret_cast<std::uintptr_t>(p) % al) ++bad_align;
    std::memset(p, 0x5a, sz);
    if (static_cast<unsigned char*>(p)[sz ? sz - 1 : 0] != 0x5a) ++unusable;
    nd->deallocate(p, sz, al);
  }
  printf("bad_align=%d unusable=%d\n", bad_align, unusable);
  OtherRes orr;
  printf("eq %d %d %d %d\n", (int)nd->is_equal(*nd), (int)nd->is_equal(orr), (int)orr.is_equal(*nd), (int)orr.is_equal(orr));
  static_assert(noexcept(std::pmr::new_delete_resource()), "noexcept");
  static_assert(std::is_base_of<std::pmr::memory_resource, OtherRes>::value, "derived");
  return 0;
}
