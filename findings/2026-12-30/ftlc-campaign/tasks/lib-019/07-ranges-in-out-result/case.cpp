#include <algorithm>
#include <cstdio>
#include <vector>
int main() {
  int src[3] = {1, 2, 3}, dst[3] = {0, 0, 0};
  auto res = std::ranges::copy(src, dst);
  printf("%td %td\n", res.in - src, res.out - dst);
  auto [in, out] = res;                 // in == past-the-end of src: compare, do not dereference
  printf("%td %d\n", in - src, *(out - 1));
  std::ranges::in_out_result<const int*, int*> r2{&src[0], &dst[1]};
  printf("%d %d\n", *r2.in, *r2.out);
  // transform with output iterator returns in_out_result too
  int sq[3] = {};
  auto r3 = std::ranges::transform(std::vector<int>{2, 3, 4}, sq, [](int x){ return x * x; });
  printf("%td %d\n", r3.out - sq, sq[2]);
}
