#include <set>
#include <vector>
#include <functional>
#include <cstdio>
int main(){
  std::vector<int> src{2, 1, 2, 2};
  std::multiset<int> a(std::from_range, src);
  std::multiset<int, std::greater<int>> b(std::from_range, src, std::greater<int>{});
  std::multiset<int> c(std::from_range, src, std::less<int>{}, std::allocator<int>{});
  printf("%zu %d %d %zu\n", a.size(), *a.begin(), *b.begin(), c.size());
  printf("%d\n", (int)a.count(2));
}
