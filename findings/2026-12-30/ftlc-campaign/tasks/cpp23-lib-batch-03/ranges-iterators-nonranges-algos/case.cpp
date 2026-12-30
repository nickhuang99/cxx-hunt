// P2408R5 Ranges iterators as inputs to non-ranges algorithms
#include <algorithm>
#include <ranges>
#include <vector>
#include <iterator>
#include <cstdio>
int main(){
  std::vector<int> v{5,1,4,2,3};
  auto sub = std::views::counted(v.begin()+1, 4);   // counted_iterator
  std::sort(sub.begin(), sub.end());
  for (int x: v) printf("%d ", x); printf("\n");
  auto i = std::ranges::find(sub.begin(), sub.end(), 4);
  printf("find_at=%ld\n", (long)(i - sub.begin()));
  std::vector<int> out;
  std::copy(sub.begin(), sub.end(), std::back_inserter(out));
  printf("out_n=%zu first=%d\n", out.size(), out[0]);
  return 0;
}
