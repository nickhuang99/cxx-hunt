#include <algorithm>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{3,1,4,1,5};
  auto it = std::min_element(v.begin(), v.end());
  std::printf("%d idx=%d\n", *it, (int)(it - v.begin()));
}
