STD = 'C++20'
P = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'
CASES = [
("join-view-iter-move", "join_view::iterator iter_move", "C++20", "ranges::iter_move(join_view::iterator)",
"""// ranges::iter_move(join_view::iterator) (C++20) — %(P)sranges/join_view/iterator/iter_move.html
#include <ranges>
#include <vector>
#include <string>
#include <cstdio>
int main(){ std::vector<std::vector<int>> vv{{1,2},{3}};
  auto jv = vv | std::views::join; auto it = jv.begin();
  int a = std::ranges::iter_move(it); ++it; int b = std::ranges::iter_move(it);
  printf("%d %d\\n", a, b); return 0; }"""),
("join-view-iter-swap", "join_view::iterator iter_swap", "C++20", "ranges::iter_swap(join_view::iterator, ...)",
"""// ranges::iter_swap(join_view::iterator) (C++20) — %(P)sranges/join_view/iterator/iter_swap.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::vector<int>> vv{{1,2},{3,4}};
  auto jv = vv | std::views::join; auto a = jv.begin(); auto b = jv.begin(); ++b;
  std::ranges::iter_swap(a, b); printf("%d %d\\n", vv[0][0], vv[0][1]); return 0; }"""),
("join-view-sentinel-cmp", "join_view::sentinel operator cmp", "C++20", "join_view iterator == sentinel",
"""// join_view::sentinel operator== (C++20) — %(P)sranges/join_view/sentinel/operator_cmp.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::vector<int>> vv{{1},{2}};
  auto jv = vv | std::views::join; auto it = jv.begin(); auto se = jv.end();
  int n=0; while (it != se) { ++it; ++n; } printf("%d %d\\n", n, (int)(it == se)); return 0; }"""),
("filter-view-iter-ctor", "filter_view::iterator ctor", "C++20", "filter_view iterator 构造/解引用",
"""// filter_view::iterator (C++20) — %(P)sranges/filter_view/iterator.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5,6}; auto fv = v | std::views::filter([](int x){ return x%2==0; });
  auto it = fv.begin(); int a = *it; ++it; int b = *it; printf("%d %d\\n", a, b); return 0; }"""),
("filter-view-iter-arith", "filter_view::iterator operator++", "C++20", "filter_view 迭代器递增/比较",
"""// filter_view::iterator operations (C++20) — %(P)sranges/filter_view/iterator.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5,6}; auto fv = v | std::views::filter([](int x){ return x>3; });
  int sum=0; for (auto it = std::ranges::begin(fv); it != std::ranges::end(fv); ++it) sum += *it;
  printf("%d\\n", sum); return 0; }"""),
("filter-view-iter-base", "filter_view::iterator base()", "C++20", "filter_view iterator base()/cache",
"""// filter_view::iterator base() (C++20) — %(P)sranges/filter_view/iterator.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4}; auto fv = v | std::views::filter([](int x){ return x%2==0; });
  auto it = fv.begin(); auto b = it.base();
  printf("%d %d\\n", (int)(b - v.begin()), *it); return 0; }"""),
("filter-view-sentinel", "filter_view::sentinel", "C++20", "filter_view sentinel 与迭代器比较",
"""// filter_view::sentinel (C++20) — %(P)sranges/filter_view/sentinel.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto fv = v | std::views::filter([](int x){ return x%2==1; });
  auto it = fv.begin(); auto se = fv.end(); int n=0; while (it != se) { ++it; ++n; }
  printf("%d %d\\n", n, (int)(it == se)); return 0; }"""),
("transform-view-iter-cmp", "transform_view::iterator operator cmp", "C++20", "transform_view 迭代器 ==/<",
"""// transform_view::iterator comparison (C++20) — %(P)sranges/transform_view/iterator/operator_cmp.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; auto tv = v | std::views::transform([](int x){ return x+1; });
  auto a = tv.begin(); auto b = a; ++b;
  printf("%d %d %d\\n", (int)(a==tv.begin()), (int)(a!=b), (int)(a<b)); return 0; }"""),
("transform-view-iter-arith", "transform_view::iterator operator arith", "C++20", "transform_view 迭代器 +/-",
"""// transform_view::iterator arithmetic (C++20) — %(P)sranges/transform_view/iterator/operator_arith2.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4}; auto tv = v | std::views::transform([](int x){ return x*10; });
  auto it = tv.begin(); it += 2; auto it2 = it - 1;
  printf("%d %d %d\\n", *it, *it2, (int)((it+1)-it)); return 0; }"""),
("transform-view-iter-move", "transform_view::iterator iter_move", "C++20", "ranges::iter_move(transform_view::iterator)",
"""// ranges::iter_move(transform_view::iterator) (C++20) — %(P)sranges/transform_view/iterator/iter_move.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{5,6,7}; auto tv = v | std::views::transform([](int x){ return x+1; });
  auto it = tv.begin(); int a = std::ranges::iter_move(it); ++it; int b = std::ranges::iter_move(it);
  printf("%d %d\\n", a, b); return 0; }"""),
("transform-view-sentinel-cmp", "transform_view::sentinel operator cmp", "C++20", "transform_view iterator == sentinel",
"""// transform_view::sentinel operator== (C++20) — %(P)sranges/transform_view/sentinel/operator_cmp.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; auto tv = v | std::views::transform([](int x){ return x*x; });
  auto it = tv.begin(); auto se = tv.end(); int n=0; while (it != se) { ++it; ++n; }
  printf("%d %d\\n", n, (int)(it == se)); return 0; }"""),
("transform-view-sentinel-diff", "transform_view::sentinel operator-", "C++20", "sentinel - iterator 距离",
"""// transform_view::sentinel operator- (C++20) — %(P)sranges/transform_view/sentinel/operator-.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto tv = v | std::views::transform([](int x){ return x; });
  auto it = tv.begin(); printf("%ld %ld\\n", (long)(tv.end() - it), (long)(tv.end() - (it+3))); return 0; }"""),
("default-sentinel", "default_sentinel_t", "C++20", "default_sentinel_t 与 count_if 哨兵",
"""// std::default_sentinel (C++20) — %(P)siterator/default_sentinel.html
#include <iterator>
#include <cstdio>
#include <type_traits>
int main(){ std::default_sentinel_t s{}; (void)s;
  printf("%d\\n", (int)std::is_empty_v<std::default_sentinel_t>); return 0; }"""),
("lazy-split-inner-iterator", "lazy_split_view::inner_iterator", "C++20", "lazy_split_view inner iterator 解引用",
"""// lazy_split_view::inner_iterator (C++20) — %(P)sranges/lazy_split_view/inner_iterator.html
#include <ranges>
#include <string>
#include <cstdio>
int main(){ std::string s = "a,b,c"; auto sv = std::views::lazy_split(s, ',');
  int n=0; for (auto sub : sv) { auto it = sub.begin(); n += (int)*it; }
  printf("%d\\n", n); return 0; }"""),
("take-view-sentinel-cmp", "take_view::sentinel operator cmp", "C++20", "take_view sentinel == iterator",
"""// take_view::sentinel operator== (C++20) — %(P)sranges/take_view/sentinel/operator_cmp.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto tv = std::views::take(v, 2);
  auto it = tv.begin(); auto se = tv.end(); int n=0; while (it != se) { ++it; ++n; }
  printf("%d %d\\n", n, (int)(it == se)); return 0; }"""),
("take-while-sentinel-cmp", "take_while_view::sentinel operator cmp", "C++20", "take_while sentinel == iterator",
"""// take_while_view::sentinel operator== (C++20) — %(P)sranges/take_while_view/sentinel/operator_cmp.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,10,4}; auto tv = v | std::views::take_while([](int x){ return x<5; });
  int s=0; for (auto it = tv.begin(); it != tv.end(); ++it) s += *it;
  printf("%d\\n", s); return 0; }"""),
("common-type", "common_type", "C++20", "common_type_t 推导",
"""// std::common_type (C++20) — %(P)stypes/common_type.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d %d\\n", (int)std::is_same_v<std::common_type_t<int,double>, double>,
  (int)std::is_same_v<std::common_type_t<int,char,short>, int>, (int)std::is_same_v<std::common_type_t<int>, int>); return 0; }"""),
("is-same", "is_same", "C++20", "is_same_v 基础",
"""// std::is_same (C++20) — %(P)stypes/is_same.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d %d\\n", (int)std::is_same_v<int,int>, (int)std::is_same_v<int,long>, (int)std::is_same_v<const int,int>); return 0; }"""),
("underlying-type", "underlying_type", "C++20", "underlying_type_t 枚举底层类型",
"""// std::underlying_type (C++20) — %(P)stypes/underlying_type.html
#include <type_traits>
#include <cstdio>
enum class E : unsigned char { A };
int main(){ printf("%d %d\\n", (int)sizeof(std::underlying_type_t<E>), (int)std::is_same_v<std::underlying_type_t<E>, unsigned char>); return 0; }"""),
("decay", "decay", "C++20", "decay_t 数组/函数/引用退化",
"""// std::decay (C++20) — %(P)stypes/decay.html
#include <type_traits>
#include <cstdio>
int f(int);
int main(){ printf("%d %d %d\\n", (int)std::is_same_v<std::decay_t<int[3]>, int*>,
  (int)std::is_same_v<std::decay_t<int&>, int>, (int)std::is_same_v<std::decay_t<decltype(f)>, int(*)(int)>); return 0; }"""),
]
