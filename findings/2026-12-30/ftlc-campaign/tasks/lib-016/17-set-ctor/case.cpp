#include <set>
#include <vector>
#include <ranges>
#include <functional>
#include <cstdio>
int main(){
  std::vector<int> src{3, 1, 2, 2};
  std::set<int> a(std::from_range, src);
  std::set<int, std::greater<int>> b(std::from_range, src, std::greater<int>{});
  std::set<int> c(std::from_range, src, std::less<int>{}, std::allocator<int>{});
  printf("%zu %d %d %zu\n", a.size(), *a.begin(), *b.begin(), c.size());
}
