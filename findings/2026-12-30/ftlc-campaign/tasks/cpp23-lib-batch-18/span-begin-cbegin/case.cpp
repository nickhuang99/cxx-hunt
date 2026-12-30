// cpp23-lib-batch-18 / span::begin, span::cbegin  [C++20 <span> [span.iterators]]
#include <span>
#include <array>
#include <cstdio>
int main() {
  int array[]{1, 3, 4, 5};
  std::span<int> sp(array);
  std::printf("first=%d ", *sp.begin());
  *sp.begin() = 2;
  std::printf("new=%d ", *sp.begin());
  std::printf("dist=%td\n", sp.end() - sp.begin());
  const std::span<const int> csp(array);
  std::printf("cfirst=%d ", *csp.cbegin());
  std::span<int> empty;
  std::printf("empty_begin_eq_end=%d ", (int)(empty.begin() == empty.end()));
  static constexpr char buf[]{'a','b','c'};
  constexpr std::span<const char, 3> cs(buf);
  static_assert(*cs.begin() == 'a');
  static_assert(cs.begin() == cs.end() - 3);
  std::printf("ce=%d ", (int)(cs.cbegin() == cs.begin()));
  std::span<int,4> fx(array);
  std::printf("fx=%d cb=%d\n", *fx.begin(), *fx.cbegin());
}
