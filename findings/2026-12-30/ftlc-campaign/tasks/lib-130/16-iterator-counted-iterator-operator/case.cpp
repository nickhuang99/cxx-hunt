#include <iterator>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{5};
  std::counted_iterator it{v.begin(), 1};
  std::printf("%d\n", *it);
  return 0;
}
