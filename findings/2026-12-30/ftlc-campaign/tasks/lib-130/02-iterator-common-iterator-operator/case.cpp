#include <iterator>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  using CI = std::common_iterator<std::vector<int>::iterator, std::vector<int>::iterator>;
  CI a{v.begin()}, b{v.begin() + 2};
  std::printf("%d\n", (int)(b - a));
  return 0;
}
