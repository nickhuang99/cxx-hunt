// std::transform_inclusive_scan (C++17, P0024R2, [transform.inclusive.scan])
// why: fused transform + inclusive prefix scan; the unary transformation applied before the scan.
#include <numeric>
#include <functional>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5}, o(5,0);
  std::transform_inclusive_scan(v.begin(), v.end(), o.begin(), std::plus<int>(), [](int x){ return x*2; });
  std::printf("t=%d,%d,%d,%d,%d\n", o[0],o[1],o[2],o[3],o[4]);
  std::transform_inclusive_scan(v.begin(), v.end(), o.begin(), std::plus<int>(), [](int x){ return x*3; }, 100);
  std::printf("init=%d,%d,%d,%d,%d\n", o[0],o[1],o[2],o[3],o[4]);
  return 0;
}
