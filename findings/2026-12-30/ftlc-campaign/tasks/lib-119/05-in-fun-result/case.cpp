#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3};
  auto r = std::ranges::for_each(v, [](int& x){ x *= 2; });
  std::printf("%d %d %d\n", v[0], v[2], (int)(r.in == v.end())); }
