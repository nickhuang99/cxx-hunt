// std::transform_reduce (C++17, P0024R2, [transform.reduce])
// why: fused map-reduce in one call; reorderable for parallel execution.
#include <numeric>
#include <functional>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5};
  std::printf("u=%d\n", std::transform_reduce(v.begin(), v.end(), 0, std::plus<int>(), [](int x){ return x*x; }));
  std::vector<int> a{1,2,3}, b{4,5,6};
  std::printf("bin=%d\n", std::transform_reduce(a.begin(), a.end(), b.begin(), 0, std::plus<int>(), std::multiplies<int>()));
  std::printf("dot=%d\n", std::transform_reduce(a.begin(), a.end(), b.begin(), 0));
  return 0;
}
