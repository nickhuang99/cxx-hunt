#include <ranges>
#include <vector>
#include <cstdio>
#include <type_traits>

int main() {
  int a[3] = {1, 2, 3};
  std::vector<int> v{4, 5, 6};
  const std::vector<int>& cv = v;
  auto cb = std::ranges::cbegin(a);   // const int*
  auto cbv = std::ranges::cbegin(v);  // const_iterator even for non-const lvalue
  auto cbcv = std::ranges::cbegin(cv);
  int t1 = std::is_same_v<decltype(std::ranges::cbegin(a)), const int*>;
  int t2 = std::is_same_v<decltype(cbv), std::vector<int>::const_iterator>;
  std::printf("%d %d %d %d%d%d %ld\n", *cb, *cbv, *cbcv, t1, t2,
              (int)(cbcv == cv.begin()), (long)(std::ranges::cend(v) - std::ranges::cbegin(v)));
  return 0;
}
