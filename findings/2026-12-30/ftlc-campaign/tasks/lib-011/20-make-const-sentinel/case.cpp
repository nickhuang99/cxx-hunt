#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1};
  auto s = std::make_const_sentinel(v.end());
  printf("%d\n", (int)(s == v.end())); }
