// P2393R1 (LWG 3366/3376): integer-class types; iota_view with __int128 difference_type must handle >2^64 sizes
#include <ranges>
#include <cstdio>
int main(){
  auto v = std::views::iota((unsigned __int128)0, (unsigned __int128)1 << 100);
  printf("sz_eq=%d\n", (int)(v.size() == ((unsigned __int128)1 << 100)));
  printf("n_hi=%d\n", (int)(v.size() >> 100));
  using V128 = std::ranges::iota_view<__int128, __int128>;
  printf("diff_sz=%zu\n", sizeof(std::ranges::range_difference_t<V128>));
}
