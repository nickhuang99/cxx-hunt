#include <algorithm>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{3,1,4,1,5};
  std::make_heap(v.begin(), v.end());
  std::sort_heap(v.begin(), v.end());
  std::printf("%d %d %d\n", v[0], v[2], v[4]);
}
