// std::sample (C++17, P0220R1, [alg.random.sample])
// why: P0220R1 adds a standard sampling algorithm (reservoir for forward iterators,
//      selection sampling for random-access) -- previously non-standard / ad-hoc.
#include <algorithm>
#include <random>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> src{1,2,3,4,5,6,7,8,9,10}, dst(4,-1);
  std::mt19937 g(42);
  auto e = std::sample(src.begin(), src.end(), dst.begin(), 4, g);
  bool in_set = true, distinct = true;
  for (size_t i = 0; i < dst.size(); ++i)
    for (size_t j = i + 1; j < dst.size(); ++j)
      if (dst[i] == dst[j]) distinct = false;
  for (int x : dst) in_set = in_set && (x >= 1 && x <= 10);
  printf("end=%ld in_set=%d distinct=%d\n", (long)(e - dst.begin()), (int)in_set, (int)distinct);
  std::vector<int> empty_dst(3,-1);
  auto e0 = std::sample(src.begin(), src.end(), empty_dst.begin(), 0, g);
  printf("zero=%ld kept=%d\n", (long)(e0 - empty_dst.begin()), empty_dst[0]);
  std::mt19937 g2(1);
  auto e5 = std::sample(src.begin(), src.end(), empty_dst.begin(), 3, g2);
  printf("all=%ld filled=%d\n", (long)(e5 - empty_dst.begin()),
         (int)std::count_if(empty_dst.begin(), empty_dst.end(), [](int x){ return x != -1; }));
  return 0;
}
