// std::reduce (C++17, P0024R2, [reduce])
// why: P0024R2 adds the execution-policy numeric family; reduce allows arbitrary reordering,
//      so it can be parallelised (no implied order like accumulate).
#include <numeric>
#include <functional>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5};
  std::printf("r1=%d r2=%d r3=%d\n", std::reduce(v.begin(), v.end()),
              std::reduce(v.begin(), v.end(), 10, std::plus<int>()),
              std::reduce(v.begin(), v.end(), 100, std::minus<int>()));
  std::vector<double> d{1.5,2.5,3.5};
  std::printf("d=%.1f\n", std::reduce(d.begin(), d.end(), 0.0));
  std::vector<int> e;
  std::printf("empty=%d\n", std::reduce(e.begin(), e.end(), 42));
  return 0;
}
