#include <iterator>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2};
  std::counted_iterator a{v.begin(), 2}, b{v.begin() + 1, 1};
  std::ranges::iter_swap(a, b);
  std::printf("%d %d\n", v[0], v[1]);
  return 0;
}
