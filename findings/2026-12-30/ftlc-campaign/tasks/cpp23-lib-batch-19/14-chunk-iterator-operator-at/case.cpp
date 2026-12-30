// cpp23-lib-batch-19 / operator[] (chunk_view::iterator)
// page: ranges/chunk view/iterator/operator at | C++23 | paper: P2442R1
#include <ranges>
#include <vector>
#include <cstdio>
#include <type_traits>
int main(){
  std::vector<int> v{1,2,3,4,5,6,7};
  auto ch = v | std::views::chunk(3);
  auto it = ch.begin();
  auto b1 = it[1];
  
  std::printf("b1=%d,%d sz=%zu b2sz=%zu\n", b1[0], b1[1], b1.size(), it[2].size());
  return 0;
}
