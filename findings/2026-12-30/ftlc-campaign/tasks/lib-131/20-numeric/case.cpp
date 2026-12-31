#include <numeric>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5};
  int s = std::accumulate(v.begin(), v.end(), 0);
  std::vector<int> o(v.size()); std::partial_sum(v.begin(), v.end(), o.begin());
  std::printf("sum=%d ps4=%d gcd=%d lcm=%d\n", s, o[4], std::gcd(12, 18), std::lcm(4, 6)); }
