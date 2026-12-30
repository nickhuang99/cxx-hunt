// ranges/subrange — iterator/sentinel pair, iterator/size pair, range ctor, get<0>/get<1>, size/empty/advance
#include <ranges>
#include <iterator>
#include <concepts>
#include <vector>
#include <array>
#include <cstdio>
int main() {
  std::vector<int> v{10, 20, 30, 40};
  std::ranges::subrange s1(v.begin() + 1, v.begin() + 3);
  std::ranges::subrange s2(v.begin(), v.begin() + 2);
  std::ranges::subrange s3(v);
  static_assert(std::ranges::sized_range<decltype(s1)>);
  static_assert(std::ranges::common_range<decltype(s1)>);
  static_assert(std::ranges::borrowed_range<decltype(s1)>);
  static_assert(std::is_same_v<std::ranges::range_value_t<decltype(s1)>, int>);
  auto [b, e] = s1;
  std::printf("s1=%zu %d %d | s2=%zu %d | s3=%zu | b=%d e-b=%td get=%d,%d\n",
              s1.size(), *b, *(e - 1), s2.size(), *s2.begin(), s3.size(), *b, e - b,
              *std::get<0>(s1), *(std::get<1>(s1) - 1));
  s1.advance(1);
  std::printf("adv=%zu front=%d\n", s1.size(), *s1.begin());
  return (s1.size() == 1 && *s1.begin() == 30 && s2.size() == 2 && s3.size() == 4) ? 0 : 1;
}
