#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3}, b{4,5,6}, o(3);
  auto r = std::ranges::transform(a, b, o.begin(), [](int x,int y){ return x*y; });
  std::printf("%d %d %d\n", o[0], o[2], (int)(r.out == o.end())); }
