// ranges::generate_n (C++20, [alg.generate] / P0896R4)
// why: assign gen() to the first n positions of a range, returning the iterator
//      past the last assigned element. C++20 has only the iterator form.
#include <algorithm>
#include <cstdio>
#include <vector>

int main() {
  // 1) basic: write 3 values from the start
  std::vector<int> v{9, 9, 9, 9, 9};
  int n = 0;
  auto i1 = std::ranges::generate_n(v.begin(), 3, [&n]() { return ++n; });
  std::printf("gen_n=%ld v=%d,%d,%d,%d,%d n=%d\n", (long)(i1 - v.begin()),
              v[0], v[1], v[2], v[3], v[4], n);

  // 2) start in the middle: prefix untouched
  auto i2 = std::ranges::generate_n(v.begin() + 3, 2, []() { return 7; });
  std::printf("mid ret=%ld v=%d,%d,%d,%d,%d\n", (long)(i2 - v.begin()),
              v[0], v[1], v[2], v[3], v[4]);

  // 3) n == 0: generator not called
  int calls = 0;
  std::vector<int> w{1, 2};
  auto i3 = std::ranges::generate_n(w.begin(), 0, [&calls]() { ++calls; return 0; });
  std::printf("n0=%d,%d ret=%ld calls=%d\n", w[0], w[1], (long)(i3 - w.begin()), calls);

  // 4) generator copied by value: internal copy mutated, outer state untouched
  int outer = 41;
  int arr[2] = {0, 0};
  std::ranges::generate_n(arr, 2, [outer]() mutable { return ++outer; });
  std::printf("arr=%d,%d outer=%d\n", arr[0], arr[1], outer);
  return 0;
}
