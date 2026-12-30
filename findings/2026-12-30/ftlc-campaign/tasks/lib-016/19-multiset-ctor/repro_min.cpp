// same family as 17-set-ctor: multiset(from_range_t, R&&, const Compare&, const Allocator&)
#include <set>
#include <vector>
#include <functional>
#include <cstdio>
int main(){
  std::vector<int> src{2, 1, 2};
  std::multiset<int> ms(std::from_range, src, std::less<int>{}, std::allocator<int>{});
  std::printf("%zu\n", ms.size());
}
