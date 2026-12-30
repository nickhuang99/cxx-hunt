// P2393R1 minimal repro: iota_view<unsigned __int128> must use a wide difference_type (integer-class type)
// so that size()/distance() of a range with >2^64 elements is correct.
#include <ranges>
#include <cstdio>
int main(){
  auto v = std::views::iota((unsigned __int128)0, (unsigned __int128)1 << 100);
  printf("size_eq_2pow100=%d diff_sz=%zu\n",
         (int)(v.size() == ((unsigned __int128)1 << 100)),
         sizeof(std::ranges::range_difference_t<decltype(v)>));
}
