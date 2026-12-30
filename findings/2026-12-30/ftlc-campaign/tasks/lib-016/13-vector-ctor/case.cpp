#include <vector>
#include <list>
#include <ranges>
#include <cstdio>
int main(){
  std::vector<int> src{1, 2, 3, 4};
  std::vector<int> a(std::from_range, src);
  std::list<int> l{5, 6};
  std::vector<int> b(std::from_range, l, std::allocator<int>{});
  std::vector<int> c(std::from_range, std::views::iota(1, 5));
  int s = 0; for (int x : c) s += x;
  printf("%zu %d %zu %d\n", a.size(), a[3], b.size(), s);
}
