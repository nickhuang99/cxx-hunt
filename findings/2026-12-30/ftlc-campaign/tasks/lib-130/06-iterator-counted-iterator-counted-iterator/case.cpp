#include <iterator>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  std::counted_iterator it{v.begin(), 3};
  std::printf("%d %d\n", *it, it.length() == 3 ? 1 : 0);
  return 0;
}
