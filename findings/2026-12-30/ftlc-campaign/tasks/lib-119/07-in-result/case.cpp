#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{5,1,4};
  auto r = std::ranges::copy(v, v.begin());
  std::printf("%d %d\n", *r.in, *r.out); }
