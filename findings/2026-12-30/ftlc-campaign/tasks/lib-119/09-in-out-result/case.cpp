#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3}, o(3);
  auto r = std::ranges::copy(a, o.begin());
  std::printf("%d %d\n", *(r.in - 1), *(r.out - 1)); }
