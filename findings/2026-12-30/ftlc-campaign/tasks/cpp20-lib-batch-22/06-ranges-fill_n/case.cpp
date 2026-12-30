// ranges::fill_n (C++20, [alg.fill] / P0896R4)
// why: fill_n takes an iterator and a count and returns the iterator past the
//      last filled element. C++20 has only the iterator form (NO range overload,
//      NO projection).
#include <algorithm>
#include <array>
#include <cstdio>
#include <vector>

int main() {
  std::vector<int> v{0, 0, 0, 0, 0};

  // 1) fill the first 3
  auto i1 = std::ranges::fill_n(v.begin(), 3, 7);
  std::printf("fill_n=%ld v=%d,%d,%d,%d,%d\n", (long)(i1 - v.begin()),
              v[0], v[1], v[2], v[3], v[4]);

  // 2) fill from the middle, return is the stop position
  auto i2 = std::ranges::fill_n(v.begin() + 2, 2, 4);
  std::printf("mid=%ld v=%d,%d,%d,%d,%d\n", (long)(i2 - v.begin()),
              v[0], v[1], v[2], v[3], v[4]);

  // 3) n == 0 leaves the range untouched, returns the start
  std::vector<int> w{1, 2, 3};
  auto i3 = std::ranges::fill_n(w.begin(), 0, 9);
  std::printf("n0=%d,%d,%d ret=%ld\n", w[0], w[1], w[2], (long)(i3 - w.begin()));

  // 4) raw pointer output iterator
  int arr[4] = {0, 0, 0, 0};
  std::ranges::fill_n(arr, 4, 6);
  std::printf("arr=%d,%d,%d,%d\n", arr[0], arr[1], arr[2], arr[3]);
  return 0;
}
