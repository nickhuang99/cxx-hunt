// cpp23-lib-batch-19 / operator==,operator<=> (slide_view::iterator)
// page: ranges/slide view/iterator/operator cmp | C++23 | paper: P2442R1
#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5,6,7};
  auto sl = v | std::views::slide(3);
  auto a = sl.begin(); auto b = a; ++b; auto c = b; ++c;
  std::printf("eq=%d ne=%d lt=%d gt=%d le=%d ge=%d\n", (int)(a==b), (int)(a!=b), (int)(a<b), (int)(b>a), (int)(a<=a), (int)(b>=c));
  auto s = a <=> c; std::printf("cmp=%d\n", s<0?-1:s>0?1:0);
  return 0;
}
