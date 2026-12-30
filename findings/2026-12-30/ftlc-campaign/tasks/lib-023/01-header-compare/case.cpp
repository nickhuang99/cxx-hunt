#include <compare>
#include <cstdio>
#include <type_traits>
struct Pt { int x, y;auto operator<=>(const Pt&) const = default; };
struct Cmp { int a; bool operator==(const Cmp&) const = default; };
int main(){
  auto s = 3 <=> 7; auto w = 1.0 <=> 2.0; auto p = 1.0f <=> (0.0f/0.0f);
  char c1 = (s<0) + (w<0) + (p==0);  // partial NaN: p unordered -> p==0 false
  std::printf("ord=%d,%d,%d,%d\n", (int)(s<0),(int)(w<0),(int)(p==0),(int)(p!=0&&p>=0));
  std::printf("named=%d%d%d%d%d%d\n", std::is_eq(s), std::is_lt(s), std::is_lteq(s), std::is_gt(s), std::is_neq(s), std::is_gteq(s));
  std::printf("cat=%d %d %d\n",
    (int)std::is_same_v<std::common_comparison_category_t<std::strong_ordering, std::weak_ordering>, std::weak_ordering>,
    (int)std::is_same_v<std::common_comparison_category_t<std::strong_ordering, std::partial_ordering>, std::partial_ordering>,
    (int)std::is_same_v<std::common_comparison_category_t<>, std::strong_ordering>);
  std::printf("rtt=%d\n", (int)std::is_same_v<std::compare_three_way_result_t<Pt, Pt>, std::strong_ordering>);
  std::printf("ctw=%d %d %d\n", (int)(std::compare_three_way{}(1,2) < 0), (int)std::three_way_comparable<Pt>, (int)std::three_way_comparable<int, std::weak_ordering>);
  std::printf("so=%d wo=%d po=%d\n", (int)(std::strong_order(1.0, 2.0) < 0), (int)(std::weak_order(1.0, 2.0) < 0), (int)(std::partial_order(1.0, 2.0) < 0));
  std::printf("fb=%d %d %d\n", (int)(std::compare_strong_order_fallback(Pt{1,2}, Pt{1,2}) == 0),
    (int)(std::compare_weak_order_fallback(1, 2) < 0), (int)(std::compare_partial_order_fallback(1.0, 2.0) < 0));
  Pt a{1,2}, b{2,1};
  std::printf("pt=%d %d %d\n", (int)(a < b), (int)(a == Pt{1,2}), (int)(a != b));
  Cmp x{1}, y{1}, z{2}; std::printf("eq=%d %d\n", (int)(x==y), (int)(x==z));
  std::printf("sz=%zu\n", c1 ? 1u : 1u);
}
