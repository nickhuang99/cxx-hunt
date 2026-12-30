// cpp23-lib-batch-19 / operator+ (chunk_view::iterator)
// page: ranges/chunk view/iterator/operator arith2 | C++23 | paper: P2442R1
#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5,6,7};
  auto ch = v | std::views::chunk(3);
  auto i = ch.begin();
  auto j = i + 2; auto k = 2 + i; auto l = j - 1;
  std::printf("plus=%d,%d diff=%ld j_eq_k=%d l_eq_a1=%d\n", *(*j).begin(), *(*k).begin(), (long)(j - i), (int)(j == k), (int)(l == i + 1));
  auto e = ch.end();
  std::printf("enddiff=%ld\n", (long)(e - i));
  return 0;
}
