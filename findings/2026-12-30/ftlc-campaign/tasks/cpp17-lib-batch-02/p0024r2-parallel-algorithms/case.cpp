// P0024R2 — parallel algorithms and execution policies
// ISO: [algorithms.parallel], [execpol]; cppreference algorithm/execution_policy_tag.html, algorithm.html
#include <algorithm>
#include <execution>
#include <numeric>
#include <vector>
#include <cstdio>
#include <type_traits>
int main(){
  static_assert(std::is_execution_policy<std::decay_t<decltype(std::execution::seq)>>::value, "");
  static_assert(std::is_execution_policy<std::decay_t<decltype(std::execution::par)>>::value, "");
  static_assert(std::is_execution_policy<std::decay_t<decltype(std::execution::par_unseq)>>::value, "");
  static_assert(std::is_execution_policy<std::decay_t<decltype(std::execution::unseq)>>::value, "");
  static_assert(!std::is_execution_policy<int>::value, "");
  std::vector<int> v{5,3,1,4,2};
  std::sort(std::execution::seq, v.begin(), v.end());
  std::printf("sorted=%d %d %d %d %d\n", v[0], v[1], v[2], v[3], v[4]);
  std::printf("reduce_seq=%d\n", std::reduce(std::execution::seq, v.begin(), v.end(), 0));
  std::vector<int> w(20, 1);
  std::sort(std::execution::par, w.begin(), w.end());
  long sp = std::reduce(std::execution::par, w.begin(), w.end(), 0L);
  long spu = std::reduce(std::execution::par_unseq, w.begin(), w.end(), 0L);
  std::for_each(std::execution::unseq, w.begin(), w.end(), [](int& x){ x += 1; });
  std::printf("par=%ld par_unseq=%ld w0=%d\n", sp, spu, w[0]);
  std::printf("count_if=%ld\n", (long)std::count_if(std::execution::par, w.begin(), w.end(), [](int x){ return x == 2; }));
  std::vector<int> sq(5);
  int tr = std::transform_reduce(std::execution::seq, v.begin(), v.end(), 0, std::plus<int>(), [](int x){ return x * x; });
  std::inclusive_scan(std::execution::seq, v.begin(), v.end(), sq.begin());
  std::printf("tr=%d scan=%d %d\n", tr, sq[0], sq[4]);
  return 0;
}
