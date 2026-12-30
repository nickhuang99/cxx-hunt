#include <deque>
#include <list>
#include <ranges>
#include <cstdio>
int main(){
  std::deque<int> src{1, 2, 3};
  std::deque<int> a(std::from_range, src);
  std::list<int> l{7, 8};
  std::deque<int> b(std::from_range, l, std::allocator<int>{});
  std::deque<int> c(std::from_range, std::views::iota(1, 4));
  printf("%zu %d %zu %zu\n", a.size(), a[2], b.size(), c.size());
}
