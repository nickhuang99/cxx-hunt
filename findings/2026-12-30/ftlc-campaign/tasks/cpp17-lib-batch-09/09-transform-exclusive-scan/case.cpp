// std::transform_exclusive_scan (C++17, P0024R2, [transform.exclusive.scan])
// why: fused transform + exclusive prefix scan; init is the first output value.
#include <numeric>
#include <functional>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4}, o(4,0);
  std::transform_exclusive_scan(v.begin(), v.end(), o.begin(), 0, std::plus<int>(), [](int x){ return x*2; });
  std::printf("t=%d,%d,%d,%d\n", o[0],o[1],o[2],o[3]);
  std::transform_exclusive_scan(v.begin(), v.end(), o.begin(), 1, std::plus<int>(), [](int x){ return x*10; });
  std::printf("init=%d,%d,%d,%d\n", o[0],o[1],o[2],o[3]);
  return 0;
}
