#include <numeric>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4};
  int s = std::accumulate(v.begin(), v.end(), 0);
  int p = std::inner_product(v.begin(), v.end(), v.begin(), 0);
  printf("%d %d %d\n", s, p, (int)std::gcd(12, 18)); }
