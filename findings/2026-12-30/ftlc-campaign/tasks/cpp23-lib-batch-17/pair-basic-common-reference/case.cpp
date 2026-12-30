// cpp23-lib-batch-17 / basic_common_reference<pair> (P2165R4 [pair.helper] utility/pair/basic common reference)
#include <utility>
#include <type_traits>
#include <cstdio>
template <class T, class U, class = void> struct has_cref : std::false_type {};
template <class T, class U> struct has_cref<T, U, std::void_t<std::common_reference_t<T, U>>> : std::true_type {};
int main() {
  using A = std::pair<int, int>;
  using B = std::pair<long, const int>;
  // [pair.helper]/1: common_reference of two pairs = pair of per-element common references
  static_assert(std::is_same_v<std::common_reference_t<A&, B&>, std::pair<long, const int&>>);
  static_assert(std::is_same_v<std::common_reference_t<A, B>, std::pair<long, int>>);
  static_assert(std::is_same_v<std::common_reference_t<A&, std::pair<long, long>&>, std::pair<long, long>>);
  static_assert(std::is_same_v<std::common_reference_t<A&, A&>, A&>);
  // negative: pair and non-pair have no common reference
  static_assert(!has_cref<A&, int&>::value);
  // same-type pairs collapse to the pair itself
  A a{1, 2};
  B b{3L, 4};
  std::common_reference_t<A&, B&> r = a;
  std::printf("r1=%ld r2=%d conv=%d ok=%d\n", r.first, r.second,
    (int)std::is_convertible_v<A&, std::common_reference_t<A&, B&>>, (int)(b.second == 4));
}
