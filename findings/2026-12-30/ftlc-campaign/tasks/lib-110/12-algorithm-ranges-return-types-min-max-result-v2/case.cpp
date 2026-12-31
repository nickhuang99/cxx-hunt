#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{4,1,9};
  auto r = std::ranges::minmax_element(v);
  std::printf("%d %d\n", *r.min, *r.max); }
