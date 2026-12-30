// probe for 11: operator<=> (chunk_view::iterator) — [range.chunk.fwd.iter] (6)
// friend constexpr auto operator<=>(const iterator&, const iterator&)
//   requires ranges::random_access_range<Base> && std::three_way_comparable<ranges::iterator_t<Base>>;
#include <ranges>
#include <vector>
#include <compare>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5,6,7};
  auto ch = v | std::views::chunk(3);
  auto a = ch.begin(); auto b = a; ++b;
  auto c = a <=> b;
  std::printf("cmp=%d\n", c<0?-1:c>0?1:0);
  return 0;
}
