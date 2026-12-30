// cpp23-lib-batch-19 / operator==,operator<=> (chunk_view::iterator)
// page: ranges/chunk view/iterator/operator cmp | C++23 | paper: P2442R1
#include <ranges>
#include <vector>
#include <cstdio>
#include <compare>
int main(){
  std::vector<int> v{1,2,3,4,5,6,7};
  auto ch = v | std::views::chunk(3);          // forward_range base -> chunk_view::iterator
  auto a = ch.begin(); auto b = a; ++b; auto c = b; ++c;
  // (1) operator== and the relational family derived from it
  std::printf("eq=%d ne=%d lt=%d gt=%d le=%d ge=%d\n", (int)(a==b), (int)(a!=b), (int)(a<b), (int)(b>a), (int)(a<=a), (int)(b>=c));
  // (6) operator<=> requires random_access_range<Base> && three_way_comparable<iterator_t<Base>>
  auto s = a <=> c;
  std::printf("cmp=%d\n", s<0?-1:s>0?1:0);
  std::printf("end_eq=%d\n", (int)(ch.end()==ch.begin()+3));
  return 0;
}
