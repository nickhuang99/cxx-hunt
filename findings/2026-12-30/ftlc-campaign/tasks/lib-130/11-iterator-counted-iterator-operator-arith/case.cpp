#include <iterator>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  std::counted_iterator it{v.begin(), 3};
  std::ranges::advance(it, 2);
  std::printf("%d %d\n", *it, (int)it.count());
  return 0;
}
