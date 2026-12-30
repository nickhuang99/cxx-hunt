// same family as 17-set-ctor: multimap(from_range_t, R&&, const Compare&, const Allocator&)
#include <map>
#include <vector>
#include <utility>
#include <functional>
#include <cstdio>
int main(){
  std::vector<std::pair<int, int>> src{{1, 10}, {2, 20}};
  std::multimap<int, int> mm(std::from_range, src, std::less<int>{}, std::allocator<std::pair<const int, int>>{});
  std::printf("%zu\n", mm.size());
}
