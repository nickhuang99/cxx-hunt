#include <algorithm>
#include <cstdio>
#include <vector>
int main() {
  int src[3] = {1, 2, 3}, dst[3] = {0, 0, 0};
  auto res = std::ranges::copy(src, dst);
  auto [in, out] = res;
  printf("%d %d\n", *in, *(out - 1));
}
