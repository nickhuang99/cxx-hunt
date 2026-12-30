// documents the ftlc documented divergence: seeded sample sequence differs from libstdc++'s
#include <algorithm>
#include <random>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> src{1,2,3,4,5,6,7,8,9,10}, dst(3,-1);
  std::mt19937 g(42);
  std::sample(src.begin(), src.end(), dst.begin(), 3, g);
  printf("%d,%d,%d\n", dst[0], dst[1], dst[2]);
  return 0;
}
