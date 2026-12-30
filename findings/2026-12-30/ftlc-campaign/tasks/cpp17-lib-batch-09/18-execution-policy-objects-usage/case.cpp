// execution::seq / par / par_unseq / unseq used as algorithm arguments (C++17 P0024R2;
// unseq is C++20 P1001R2). why: every parallel algorithm overload accepts these const objects.
#include <execution>
#include <algorithm>
#include <numeric>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{3,1,2};
  std::sort(std::execution::par, v.begin(), v.end());
  int s = 0;
  std::for_each(std::execution::seq, v.begin(), v.end(), [&](int x){ s += x; });
  std::for_each(std::execution::par_unseq, v.begin(), v.end(), [&](int){});
  std::for_each(std::execution::unseq, v.begin(), v.end(), [&](int){});
  int r = std::reduce(std::execution::seq, v.begin(), v.end(), 0);
  std::vector<int> o(3,0);
  std::inclusive_scan(std::execution::seq, v.begin(), v.end(), o.begin());
  printf("v=%d,%d,%d s=%d r=%d scan=%d,%d,%d\n", v[0],v[1],v[2],s,r,o[0],o[1],o[2]);
  return 0;
}
