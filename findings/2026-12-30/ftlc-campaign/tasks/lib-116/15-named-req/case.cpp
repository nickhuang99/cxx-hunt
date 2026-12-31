#include <cstdio>
#include <iterator>
#include <vector>
#include <algorithm>
int main(){ std::vector<int> v{3,1,2}; std::sort(v.begin(), v.end());
  std::printf("%d %d %zu\n", v.front(), v.back(), v.size()); }
