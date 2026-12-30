#include <map>
#include <vector>
#include <utility>
#include <functional>
#include <cstdio>
int main(){
  std::vector<std::pair<int, int>> src{{2, 20}, {1, 10}, {2, 21}};
  std::multimap<int, int> a(std::from_range, src);
  std::multimap<int, int, std::greater<int>> b(std::from_range, src, std::greater<int>{});
  std::multimap<int, int> c(std::from_range, src, std::less<int>{}, std::allocator<std::pair<const int, int>>{});
  printf("%zu %zu %d %zu\n", a.size(), a.count(2), b.begin()->first, c.size());
}
