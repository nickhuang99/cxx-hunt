// P2302R4 ranges::contains / contains_subrange
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5};
  std::vector<int> sub{3,4};
  printf("c2=%d c9=%d sub=%d sub_no=%d\n", (int)std::ranges::contains(v, 2), (int)std::ranges::contains(v, 9),
    (int)std::ranges::contains_subrange(v, sub), (int)std::ranges::contains_subrange(v, std::vector<int>{4,3}));
  return 0;
}
