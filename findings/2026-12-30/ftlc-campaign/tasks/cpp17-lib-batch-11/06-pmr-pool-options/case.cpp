#include <memory_resource>
#include <cstdio>
#include <cstddef>
#include <type_traits>
int main(){
  static_assert(std::is_same<decltype(std::pmr::pool_options::max_blocks_per_chunk), std::size_t>::value, "size_t m");
  static_assert(std::is_same<decltype(std::pmr::pool_options::largest_required_pool_block), std::size_t>::value, "size_t l");
  static_assert(std::is_aggregate<std::pmr::pool_options>::value, "aggregate");
  static_assert(std::is_trivially_copyable<std::pmr::pool_options>::value, "trivial");
  std::pmr::pool_options def{};                 // value-initialised -> zero
  printf("default %zu %zu\n", def.max_blocks_per_chunk, def.largest_required_pool_block);
  std::pmr::pool_options a{4, 256};
  printf("agg %zu %zu\n", a.max_blocks_per_chunk, a.largest_required_pool_block);
  a.max_blocks_per_chunk = 16; a.largest_required_pool_block = 512;
  std::pmr::pool_options b = a;
  printf("copy %zu %zu\n", b.max_blocks_per_chunk, b.largest_required_pool_block);
  std::pmr::unsynchronized_pool_resource r(a);
  std::pmr::pool_options got = r.options();
  printf("roundtrip_ge=%d\n", (int)(got.max_blocks_per_chunk > 0 && got.largest_required_pool_block >= 512));
  return 0;
}
