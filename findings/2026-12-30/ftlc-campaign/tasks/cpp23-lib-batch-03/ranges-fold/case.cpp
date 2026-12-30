// P2322R6 Ranges fold algorithms
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4};
  int a = std::ranges::fold_left(v, 0, [](int s, int x){ return s*10 + x; });
  int b = std::ranges::fold_right(v, 0, [](int x, int s){ return s*10 + x; });
  auto c = std::ranges::fold_left_first(v, [](int s, int x){ return s + x; });
  auto d = std::ranges::fold_left_with_iter(v, 0, [](int s, int x){ return s + x; });
  printf("a=%d b=%d c=%d d=%d in=%zu\n", a, b, *c, d.value, (size_t)std::distance(v.begin(), d.in));
  return 0;
}
