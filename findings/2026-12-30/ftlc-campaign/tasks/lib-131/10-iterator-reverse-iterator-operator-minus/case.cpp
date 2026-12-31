#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4}; auto r = v.rbegin();
  auto r2 = r + 3;
  std::printf("diff=%ld bdiff=%ld val=%d\n", (long)(r2 - r), (long)(r - r2), *r2); }
