#include <iterator>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4};
  using CI = std::common_iterator<std::vector<int>::iterator, std::vector<int>::iterator>;
  CI a{v.begin()};
  std::ranges::advance(a, 2);
  std::printf("%d\n", *a);
  return 0;
}
