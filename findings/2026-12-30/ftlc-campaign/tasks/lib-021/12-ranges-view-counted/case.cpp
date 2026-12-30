#include <ranges>
#include <iterator>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5};
  auto c = std::views::counted(v.begin(), 3);
  static_assert(std::ranges::random_access_range<decltype(c)>);
  int s = 0; for (int x : c) s += x;
  std::printf("%d %d %d\n", (int)c.size(), s, *c.begin());
  std::counted_iterator<std::vector<int>::iterator> it(v.begin() + 1, 2);
  std::printf("%d %d\n", (int)it.count(), *it);
}
