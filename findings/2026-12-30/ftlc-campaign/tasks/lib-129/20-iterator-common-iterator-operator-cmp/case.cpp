#include <iterator>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2};
  using CI = std::common_iterator<std::vector<int>::iterator, std::vector<int>::iterator>;
  CI a{v.begin()}, b{v.begin() + 1};
  std::printf("%d %d\n", a == b ? 1 : 0, a != b ? 1 : 0);
  return 0;
}
