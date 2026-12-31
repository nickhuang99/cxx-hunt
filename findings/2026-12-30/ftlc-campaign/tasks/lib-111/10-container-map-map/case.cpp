#include <map>
#include <vector>
#include <utility>
#include <functional>
#include <cstdio>
int main(){
  std::vector<std::pair<int, int>> src{{2, 20}, {1, 10}, {2, 99}};
  std::map<int, int> a(std::from_range, src);
  std::map<int, int, std::greater<int>> b(std::from_range, src, std::greater<int>{});
  std::map<int, int> c(std::from_range, src, std::less<int>{}, std::allocator<std::pair<const int, int>>{});
  std::map<int, int> d(std::from_range, src, std::allocator<std::pair<const int, int>>{});
  printf("%zu %d %d %d %zu %zu\n", a.size(), a.at(1), a.at(2), b.begin()->first, c.size(), d.size());
}
