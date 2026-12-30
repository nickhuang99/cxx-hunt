#include <iterator>
#include <concepts>
#include <type_traits>
#include <cstdio>
#include <cstddef>
#include <vector>
#include <list>
#include <forward_list>
#include <string>
#include <algorithm>
#include <ranges>
#include <utility>
// common_iterator<I,S>: adapts a non-common range (distinct iterator/sentinel) into a common_range.
#include <cstdint>
struct Snt {
  int* end;
  friend bool operator==(int* p, Snt s) { return p == s.end; }
  friend bool operator==(Snt s, int* p) { return p == s.end; }
  friend long operator-(Snt s, int* p) { return s.end - p; }
  friend long operator-(int* p, Snt s) { return p - s.end; }
};
int main(){
  int a[5] = {1,2,3,4,5};
  using CI = std::common_iterator<int*, Snt>;
  static_assert(std::input_or_output_iterator<CI>);
  static_assert(std::forward_iterator<CI>);
  static_assert(std::sentinel_for<CI, CI>);
  CI b = CI(a); CI e = CI(Snt{a + 5});
  CI first = b;
  int sum = 0, n = 0;
  CI start = b;
  for (; !(start == e); ++start) { sum += *start; ++n; }
  std::printf("sum=%d n=%d ge=%ld base_ok=%d eq=%d\n", sum, n, (long)(e - b),
    (int)(*first == 1), (int)(b != e));
  return 0;
}
