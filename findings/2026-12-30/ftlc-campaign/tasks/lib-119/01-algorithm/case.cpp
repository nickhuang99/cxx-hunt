#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{3,1,2}; std::sort(v.begin(), v.end());
  std::printf("%d %d %d\n", v[0], v[1], *std::max_element(v.begin(), v.end())); }
