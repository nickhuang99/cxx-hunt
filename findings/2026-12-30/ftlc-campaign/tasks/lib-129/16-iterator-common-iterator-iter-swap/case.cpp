#include <iterator>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2};
  using CI = std::common_iterator<std::vector<int>::iterator, std::vector<int>::iterator>;
  CI a{v.begin()}, b{v.begin() + 1};
  std::ranges::iter_swap(a, b);
  std::printf("%d %d\n", v[0], v[1]);
  return 0;
}
