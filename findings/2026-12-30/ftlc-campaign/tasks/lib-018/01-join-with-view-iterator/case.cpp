#include <ranges>
#include <vector>
#include <list>
#include <string>
#include <cstdio>
#include <type_traits>
#include <concepts>
#include <iterator>

int main() {
  std::vector<std::string> v{"ab", "cd", "ef"};
  auto jw = v | std::views::join_with('-');
  using I = std::ranges::iterator_t<decltype(jw)>;
  auto it = jw.begin();
  std::printf("deref=%c", *it);
  ++it; std::printf("%c", *it);
  ++it; std::printf("%c", *it);   // the pattern element
  ++it; std::printf("%c", *it);
  --it; std::printf(" back=%c", *it);
  std::printf(" | bidi=%d fwd=%d dflt=%d valsize=%zu\n",
              (int)std::ranges::bidirectional_range<decltype(jw)>,
              (int)std::ranges::forward_range<decltype(jw)>,
              (int)std::default_initializable<I>, sizeof(typename I::value_type));
  int n = 0;
  for (auto i = jw.begin(); i != jw.end(); ++i) ++n;
  std::printf("scan=%d eq_begin_end=%d\n", n, (int)(jw.begin() == jw.end()));
  // converting constructor iterator<!Const> -> iterator<Const>  [range.join.with.iterator] (2)
  std::ranges::const_iterator_t<decltype(jw)> cit = jw.begin();
  std::printf("const_deref=%c\n", *cit);
}
