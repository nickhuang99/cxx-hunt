#include <iterator>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{7};
  using CI = std::common_iterator<std::vector<int>::iterator, std::vector<int>::iterator>;
  CI ci{v.begin()};
  int x = *ci;
  std::printf("%d %d\n", x, (int)ci->size() == 0 ? 0 : 1);
  return 0;
}
