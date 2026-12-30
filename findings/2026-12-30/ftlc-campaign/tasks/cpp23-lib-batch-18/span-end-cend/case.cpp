// cpp23-lib-batch-18 / span::end, span::cend  [C++20 <span> [span.iterators]]
#include <span>
#include <array>
#include <iterator>
#include <cstdio>
int main() {
  int array[]{1, 3, 4, 5};
  std::span<int> sp(array);
  std::printf("last=%d ", *(sp.end() - 1));
  std::printf("n=%d ", (int)std::distance(sp.begin(), sp.end()));
  const std::span<const int> csp(array);
  std::printf("cend_last=%d ", *(csp.cend() - 1));
  std::span<int> empty;
  std::printf("empty_eq=%d ", (int)(empty.end() == empty.begin()));
  static constexpr char buf[]{'h','e','l','l','o'};
  constexpr std::span<const char, 5> cs(buf);
  static_assert(cs.end() - cs.begin() == 5);
  static_assert(*(cs.end() - 1) == 'o');
  std::span<int,4> fx(array);
  fx.end()[-1] = 9;
  std::printf("fxlast=%d cend=%d\n", array[3], (int)(fx.cend() == fx.end()));
}
