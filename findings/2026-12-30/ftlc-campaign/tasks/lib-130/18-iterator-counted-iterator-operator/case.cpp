#include <iterator>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  std::counted_iterator a{v.begin(), 3}, b{v.begin() + 2, 1};
  std::printf("%d\n", (int)(b - a));
  return 0;
}
