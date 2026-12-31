#include <iterator>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  std::counted_iterator a{v.begin(), 3}, b{v.begin(), 3}, c{v.begin() + 1, 2};
  std::printf("%d %d\n", a == b ? 1 : 0, a == c ? 1 : 0);
  return 0;
}
