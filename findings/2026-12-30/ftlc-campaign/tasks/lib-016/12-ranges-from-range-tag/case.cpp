#include <ranges>
#include <vector>
#include <list>
#include <cstdio>
int main(){
  std::vector<int> src{1, 2, 3};
  std::vector<int> v(std::from_range, src);
  std::vector<int> w(std::from_range, src, std::allocator<int>{});
  std::list<int> l(std::from_range, src);
  printf("%zu %zu %d %d\n", v.size(), l.size(), v[2], (int)(v == w));
}
