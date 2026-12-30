// cpp23-lib-batch-19 / operator==, operator<=> (cartesian_product_view::iterator)
// page: ranges/cartesian product view/iterator/operator cmp | C++23 | paper: P2374R4/P2540R1
#include <ranges>
#include <vector>
#include <string>
#include <cstdio>
int main(){
  std::vector<int> a{1,2}; std::string b="xy";
  auto cp = std::views::cartesian_product(a, b);
  auto i = cp.begin(); auto j = i; ++j;
  auto k = cp.begin(); ++k; ++k;
  // iterator vs iterator: ==, !=, <, >, <=, >=, <=>
  std::printf("eq=%d ne=%d lt=%d gt=%d le=%d ge=%d\n", (int)(i==j), (int)(i!=j), (int)(i<j), (int)(j>i), (int)(i<=i), (int)(i>=j));
  auto sp = i<=>j;
  std::printf("cmp=%d k_gt_j=%d\n", sp<0?-1:sp>0?1:0, (int)(k>j));
  // iterator vs default_sentinel: [range.cartesian.iterator] operator==(iterator, default_sentinel_t)
  int n=0; for (auto it=cp.begin(); it!=std::default_sentinel; ++it) ++n;
  std::printf("n=%d beg_eq_sent=%d\n", n, (int)(cp.begin()==std::default_sentinel));
  // boundary: single-element range => 1 tuple; single-range product
  std::vector<int> one{7};
  auto cp1 = std::views::cartesian_product(one);
  std::printf("one=%d s_one=%d s_2x2=%d\n", std::get<0>(*cp1.begin()), (int)(cp1.begin()!=std::default_sentinel), (int)(std::views::cartesian_product(a,b).begin()!=std::default_sentinel));
  return 0;
}
