// cpp23-lib-batch-19 / operator* (chunk_view::iterator)
// page: ranges/chunk view/iterator/operator* | C++23 | paper: P2442R1
#include <ranges>
#include <vector>
#include <cstdio>
#include <type_traits>
int main(){
  std::vector<int> v{1,2,3,4,5,6,7};
  auto ch = v | std::views::chunk(3);
  auto it = ch.begin();
  auto blk = *it;
  static_assert(std::ranges::random_access_range<decltype(blk)>);
  std::printf("sz=%zu vals=%d%d%d\n", blk.size(), blk[0], blk[1], blk[2]);
  ++it; std::printf("last=%zu %d\n", (*it).size(), *(*it).begin());
  return 0;
}
