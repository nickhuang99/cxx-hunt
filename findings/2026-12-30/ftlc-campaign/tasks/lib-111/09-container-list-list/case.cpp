#include <list>
#include <vector>
#include <ranges>
#include <cstdio>
int main(){
  std::vector<int> src{1, 2, 3};
  std::list<int> a(std::from_range, src);
  std::list<int> b(std::from_range, src, std::allocator<int>{});
  std::list<int> c(std::from_range, std::views::iota(1, 3));
  auto it = a.begin(); ++it;
  printf("%zu %d %zu\n", a.size(), *it, b.size() + c.size());
}
