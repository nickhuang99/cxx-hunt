#include <iterator>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  std::common_iterator<std::vector<int>::iterator, std::vector<int>::iterator> ci{v.begin()};
  std::printf("%d\n", *ci);
  return 0;
}
