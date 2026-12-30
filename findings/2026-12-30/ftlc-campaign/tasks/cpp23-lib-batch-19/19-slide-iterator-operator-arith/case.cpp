// cpp23-lib-batch-19 / operator+/- (slide_view::iterator)
// page: ranges/slide view/iterator/operator arith2 | C++23 | paper: P2442R1
#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5,6,7};
  auto sl = v | std::views::slide(3);
  auto i = sl.begin();
  auto j = i + 2; auto k = 2 + i; auto l = j - 1;
  std::printf("j0=%d k0=%d diff=%ld j_eq_k=%d l_eq=%d\n", (*j)[0], (*k)[0], (long)(j - i), (int)(j == k), (int)(l == i + 1));
  auto e = sl.end();
  std::printf("enddiff=%ld\n", (long)(e - i));
  return 0;
}
