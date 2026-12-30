#include <numeric>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v(4); std::iota(v.begin(), v.end(), 10);
  int r = std::reduce(v.begin(), v.end(), 0);
  printf("%d %d %ld\n", v[0], r, (long)std::midpoint(2L, 10L)); }
