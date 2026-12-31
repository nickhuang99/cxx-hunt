#include <iterator>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  std::counted_iterator it{v.begin(), 2};
  std::printf("%d %d\n", (int)it.count(), it.length() == 2 ? 1 : 0);
  return 0;
}
