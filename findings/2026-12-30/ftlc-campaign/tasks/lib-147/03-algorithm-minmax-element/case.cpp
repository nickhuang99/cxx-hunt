#include <algorithm>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{5,2,9,1};
  auto r = std::minmax_element(v.begin(), v.end());
  std::printf("%d %d\n", *r.first, *r.second);
}
