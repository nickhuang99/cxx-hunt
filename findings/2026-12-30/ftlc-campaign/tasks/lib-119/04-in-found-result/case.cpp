#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3};
  auto r = std::ranges::next_permutation(v);
  std::printf("%d %d\n", (int)r.found, (int)(r.in == v.end() - 0 || r.in != v.begin())); }
