#include <forward_list>
#include <vector>
#include <ranges>
#include <cstdio>
int main(){
  std::vector<int> src{1, 2, 3};
  std::forward_list<int> a(std::from_range, src);
  std::vector<int> v{4, 5};
  std::forward_list<int> b(std::from_range, v, std::allocator<int>{});
  int first = *a.begin();
  int s = 0; for (int x : a) s += x;
  printf("%d %d %zu\n", first, s, (std::size_t)(b.begin() != b.end() ? 1 : 0));
}
