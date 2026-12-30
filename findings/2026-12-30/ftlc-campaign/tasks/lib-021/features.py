STD = "c++20"

# lib-021: 20 C++20 library member pages (ranges adaptors / numeric / coroutine / format)
# 三方实测 -std=c++20 -O0: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
FEATURES = [
 dict(slug="01-ranges-basic-istream-view", feature="std::ranges::basic_istream_view / views::istream (ranges)", paper="P0896R4",
      page="ranges/basic_istream_view",
      note="istringstream '10 20 30 x' stops on non-int; views::istream<int>(in2) alias",
      code=r'''#include <ranges>
#include <sstream>
#include <cstdio>
int main(){
  std::istringstream in("10 20 30 x");
  std::ranges::basic_istream_view<int, char> v{in};
  int sum = 0, n = 0;
  for (int x : v) { sum += x; ++n; }
  std::istringstream in2("7 8");
  auto w = std::views::istream<int>(in2);
  int n2 = 0, s2 = 0;
  for (int x : w) { s2 += x; ++n2; }
  std::printf("%d %d %d %d\n", n, sum, n2, s2);
}
'''),
 dict(slug="02-ranges-all-view", feature="std::views::all / all_view", paper="P0896R4",
      page="ranges/all_view",
      note="all(lvalue) -> ref_view; all(rvalue) -> owning_view; lvalue mutation visible through view",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
#include <type_traits>
int main(){
  std::vector<int> v{1,2,3};
  auto r = std::views::all(v);
  static_assert(std::is_same_v<decltype(r), std::ranges::ref_view<std::vector<int>>>);
  v.push_back(4);
  int n = 0; for (int x : r) n += x;
  auto o = std::views::all(std::vector<int>{5,6});
  static_assert(std::is_same_v<decltype(o), std::ranges::owning_view<std::vector<int>>>);
  std::printf("%d %d %d\n", n, (int)r.size(), (int)o.size());
}
'''),
 dict(slug="03-ranges-ref-view", feature="std::ranges::ref_view", paper="P0896R4",
      page="ranges/ref_view",
      note="ref_view::base() aliases the underlying vector; mutation reflected",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{4,5,6};
  std::ranges::ref_view<std::vector<int>> r(v);
  std::printf("%d %d %d %d\n", (int)(r.base().data() == v.data()), (int)r.size(), (int)r.empty(), *r.begin());
  v[0] = 9;
  std::printf("%d\n", *r.begin());
}
'''),
 dict(slug="04-ranges-filter-view", feature="std::ranges::filter_view", paper="P0896R4",
      page="ranges/filter_view",
      note="filter_view base()/size via base; empty result for >4 threshold edge",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5,6};
  auto evens = std::views::filter(v, [](int x){ return x % 2 == 0; });
  static_assert(std::ranges::input_range<decltype(evens)>);
  int n = 0, s = 0; for (int x : evens) { ++n; s += x; }
  std::printf("%d %d %d\n", n, s, (int)evens.base().size());
  auto gt = std::views::filter(v, [](int x){ return x > 4; });
  int c = 0; for (int x : gt) ++c;
  std::printf("%d\n", c);
}
'''),
 dict(slug="05-ranges-transform-view", feature="std::ranges::transform_view", paper="P0896R4",
      page="ranges/transform_view",
      note="transform_view::size() and base() on sized input",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  auto sq = std::views::transform(v, [](int x){ return x * x; });
  int s = 0; for (int x : sq) s += x;
  std::printf("%d %d %d\n", (int)sq.size(), s, (int)sq.base().size());
}
'''),
 dict(slug="06-ranges-take-view", feature="std::ranges::take_view", paper="P0896R4",
      page="ranges/take_view",
      note="take(3) of 5; take(10) clamps; take_view::size(), base()",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5};
  auto t = std::views::take(v, 3);
  int s = 0, n = 0; for (int x : t) { s += x; ++n; }
  auto t2 = std::views::take(v, 10);
  int n2 = 0; for (int x : t2) ++n2;
  std::printf("%d %d %d %d %d\n", n, s, n2, (int)t.size(), (int)t.base().size());
}
'''),
 dict(slug="07-ranges-take-while-view", feature="std::ranges::take_while_view", paper="P0896R4",
      page="ranges/take_while_view",
      note="take_while stops at first false (10); predicate never true -> 0 elements",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,10,4};
  auto tw = std::views::take_while(v, [](int x){ return x < 5; });
  int s = 0; for (int x : tw) s += x;
  std::printf("%d %d\n", s, (int)tw.base().size());
  auto tw2 = std::views::take_while(v, [](int x){ return x > 100; });
  int n = 0; for (int x : tw2) ++n;
  std::printf("%d\n", n);
}
'''),
 dict(slug="08-ranges-drop-view", feature="std::ranges::drop_view", paper="P0896R4",
      page="ranges/drop_view",
      note="drop(2) of 5; drop(10) -> empty; drop_view::size()/base()",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5};
  auto d = std::views::drop(v, 2);
  int n = 0, s = 0; for (int x : d) { ++n; s += x; }
  std::printf("%d %d %d %d\n", n, s, (int)d.size(), (int)d.base().size());
  auto d2 = std::views::drop(v, 10);
  std::printf("%d\n", d2.empty() ? 1 : 0);
}
'''),
 dict(slug="09-ranges-drop-while-view", feature="std::ranges::drop_while_view", paper="P0896R4",
      page="ranges/drop_while_view",
      note="drop_while drops leading <3 only; subsequent 1,2 kept; base()",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,5,1,2};
  auto dw = std::views::drop_while(v, [](int x){ return x < 3; });
  int n = 0, s = 0; for (int x : dw) { ++n; s += x; }
  std::printf("%d %d %d\n", n, s, (int)dw.base().size());
}
'''),
 dict(slug="10-ranges-lazy-split-view", feature="std::ranges::lazy_split_view", paper="P2210R2",
      page="ranges/lazy_split_view",
      note="lazy_split ',' on 'a,bb,,c' -> 4 pieces/4 chars; multi-char pattern string_view '--' -> 3 pieces",
      code=r'''#include <ranges>
#include <string>
#include <string_view>
#include <cstdio>
int main(){
  std::string s = "a,bb,,c";
  auto sp = std::views::lazy_split(s, ',');
  int pieces = 0, chars = 0;
  for (auto p : sp) { ++pieces; chars += (int)std::ranges::distance(p); }
  std::printf("%d %d %d\n", pieces, chars, (int)sp.base().size());
  std::string t = "x--y--z";
  std::string_view pat = "--";
  auto sp2 = std::views::lazy_split(t, pat);
  int p2 = 0; for (auto q : sp2) ++p2;
  std::printf("%d\n", p2);
}
'''),
 dict(slug="11-ranges-split-view", feature="std::ranges::split_view", paper="P0896R4",
      page="ranges/split_view",
      note="split with string_view(\",\") pattern (C++20 range-pattern form); 4 pieces/4 chars; multi-char pattern 'bb' -> 2",
      code=r'''#include <ranges>
#include <string>
#include <string_view>
#include <cstdio>
int main(){
  std::string s = "a,bb,,c";
  auto sp = std::views::split(s, std::string_view(","));
  int pieces = 0, chars = 0;
  for (auto p : sp) { ++pieces; chars += (int)std::ranges::distance(p); }
  std::printf("%d %d %d\n", pieces, chars, (int)sp.base().size());
  auto sp2 = std::views::split(s, std::string_view("bb"));
  int p2 = 0; for (auto q : sp2) ++p2;
  std::printf("%d\n", p2);
}
'''),
 dict(slug="12-ranges-view-counted", feature="std::views::counted / counted_iterator", paper="P0896R4",
      page="ranges/view_counted",
      note="views::counted(iter,3) is random_access; std::counted_iterator count()/deref",
      code=r'''#include <ranges>
#include <iterator>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5};
  auto c = std::views::counted(v.begin(), 3);
  static_assert(std::ranges::random_access_range<decltype(c)>);
  int s = 0; for (int x : c) s += x;
  std::printf("%d %d %d\n", (int)c.size(), s, *c.begin());
  std::counted_iterator<std::vector<int>::iterator> it(v.begin() + 1, 2);
  std::printf("%d %d\n", (int)it.count(), *it);
}
'''),
 dict(slug="13-ranges-common-view", feature="std::ranges::common_view / views::common", paper="P0896R4",
      page="ranges/common_view",
      note="take_while_view is not common_range (begin/end sentinel differ); views::common makes it common_range; iteration count and base() preserved",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  auto tw = std::views::take_while(v, [](int x){ return x < 10; });
  std::printf("%d\n", (int)std::ranges::common_range<decltype(tw)>);
  auto cv = std::views::common(tw);
  static_assert(std::ranges::common_range<decltype(cv)>);
  int n = 0; for (int x : cv) ++n;
  std::printf("%d %d %d\n", n, (int)(cv.begin() == cv.end()), (int)cv.base().base().size());
}
'''),
 dict(slug="14-ranges-elements-view", feature="std::ranges::elements_view", paper="P0896R4",
      page="ranges/elements_view",
      note="elements<1> on vector<pair<int,string>> sums size; elements<0> on tuple<int,char> via views::elements",
      code=r'''#include <ranges>
#include <vector>
#include <string>
#include <tuple>
#include <cstdio>
int main(){
  std::vector<std::pair<int,std::string>> v{{1,"one"},{2,"two"},{3,"three"}};
  auto ev = std::views::elements<1>(v);
  int total = 0;
  for (const std::string& s : ev) total += (int)s.size();
  std::printf("%d %d\n", (int)ev.size(), total);
  auto ev0 = std::views::elements<0>(v);
  int s0 = 0; for (int x : ev0) s0 += x;
  std::printf("%d\n", s0);
  std::vector<std::tuple<int,char>> t{{1,'a'},{2,'b'}};
  auto tv = std::views::elements<1>(t);
  for (char c : tv) std::printf("%c", c);
  std::printf("\n");
}
'''),
 dict(slug="15-ranges-keys-view", feature="std::ranges::keys_view / views::keys", paper="P0896R4",
      page="ranges/keys_view",
      note="views::keys(vector<pair<int,double>>) is elements_view<ref_view,...>,0; views::keys(std::map)",
      code=r'''#include <ranges>
#include <vector>
#include <map>
#include <cstdio>
#include <type_traits>
int main(){
  std::vector<std::pair<int,double>> v{{1,1.5},{2,2.5}};
  auto kv = std::views::keys(v);
  static_assert(std::is_same_v<decltype(kv),
      std::ranges::elements_view<std::ranges::ref_view<std::vector<std::pair<int,double>>>, 0>>);
  int s = 0; for (int k : kv) s += k;
  std::map<int,int> m{{1,10},{2,20},{3,30}};
  int ksum = 0; for (const int& k : std::views::keys(m)) ksum += k;
  std::printf("%d %d\n", s, ksum);
}
'''),
 dict(slug="16-numeric-constants", feature="std::numbers::pi / e / pi_v / sqrt2 / ln2 / phi / log10e / log2e", paper="P0631R8",
      page="numeric/constants",
      note="double constants + variable template pi_v<float>; static_assert on log2e",
      code=r'''#include <numbers>
#include <cmath>
#include <cstdio>
int main(){
  double pi = std::numbers::pi;
  std::printf("%d %d %.6f %.6f\n",
              (int)(std::fabs(std::numbers::e - 2.718281828459045) < 1e-12),
              (int)(std::numbers::pi_v<float> == (float)std::numbers::pi),
              std::numbers::sqrt2, std::numbers::ln2);
  static_assert(std::numbers::log2e > 0);
  std::printf("%.6f %.6f %.6f\n", std::numbers::phi, std::numbers::log10e, pi);
}
'''),
 dict(slug="17-numeric-midpoint", feature="std::midpoint", paper="P0811R3",
      page="numeric/midpoint",
      note="int/long/pointer/float midpoint; no overflow at INT_MAX with INT_MAX-1",
      code=r'''#include <numeric>
#include <cstdio>
#include <limits>
int main(){
  std::printf("%d %d %ld %.2f\n", std::midpoint(2, 4), std::midpoint(-1, 4),
              (long)std::midpoint(2L, 5L), std::midpoint(1.0, 3.0));
  int a = std::numeric_limits<int>::max(), b = a - 1;
  std::printf("%d %d\n", std::midpoint(a, b), std::midpoint(a, 0));
  int arr[4] = {0,1,2,3};
  std::printf("%ld\n", (long)(std::midpoint(&arr[0], &arr[4]) - &arr[0]));
}
'''),
 dict(slug="18-numeric-lerp", feature="std::lerp", paper="P0811R3",
      page="numeric/lerp",
      note="double/float lerp at t=0,0.5,1; t=0.25; float overload",
      code=r'''#include <cmath>
#include <cstdio>
int main(){
  std::printf("%.2f %.2f %.2f %.2f\n", std::lerp(1.0, 3.0, 0.5), std::lerp(1.0, 3.0, 0.0),
              std::lerp(1.0, 3.0, 1.0), std::lerp(2.0, 10.0, 0.25));
  std::printf("%.2f %.2f\n", std::lerp(1.0f, 3.0f, 0.5f), std::lerp(-1.0, 1.0, 0.5));
}
'''),
 dict(slug="19-coroutine", feature="<coroutine>: coroutine_handle / suspend_always / suspend_never / coroutine_traits / noop_coroutine", paper="P0912R5",
      page="coroutine",
      note="minimal generator with promise_type: co_yield 1; co_yield 2; handle resume/done/promise; coroutine_traits; noop_coroutine resume",
      code=r'''#include <coroutine>
#include <cstdio>
#include <type_traits>
struct Gen {
  struct promise_type {
    int value = 0;
    Gen get_return_object(){ return Gen{std::coroutine_handle<promise_type>::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    std::suspend_always yield_value(int v){ value = v; return {}; }
    void return_void(){}
    void unhandled_exception(){}
  };
  std::coroutine_handle<promise_type> h;
  ~Gen(){ if (h) h.destroy(); }
};
Gen g(){ co_yield 1; co_yield 2; }
int main(){
  auto gen = g();
  int s = 0;
  while (!gen.h.done()) {
    gen.h.resume();
    if (gen.h.done()) break;
    s += gen.h.promise().value;
  }
  static_assert(std::is_same_v<std::coroutine_traits<Gen, int>::promise_type, Gen::promise_type>);
  std::suspend_always sa; std::suspend_never sn;
  std::coroutine_handle<> nh = std::noop_coroutine();
  nh.resume();
  std::printf("%d %d %d %d\n", s, (int)sa.await_ready(), (int)sn.await_ready(), (int)(gen.h && gen.h.done()));
}
'''),
 dict(slug="20-utility-format", feature="std::format / std::format_error / std::format_to_n / std::vformat (<format>)", paper="P0645R10",
      page="utility/format",
      note="format('{}-{:.2f}-{:04d}'); positional '{1}{0}{1}'; runtime std::vformat with too few args -> std::format_error; format_to_n truncation size",
      code=r'''#include <format>
#include <string>
#include <cstdio>
int main(){
  std::string s = std::format("{}-{:.2f}-{:04d}", "x", 3.14159, 7);
  std::printf("%s\n", s.c_str());
  std::string t = std::format("{1}{0}{1}", 'a', "bc");
  std::printf("%s\n", t.c_str());
  std::string fmt = "{0} {1}";
  int one = 1;
  try {
    std::string bad = std::vformat(fmt, std::make_format_args(one));
    std::printf("nothrow\n");
  } catch (const std::format_error&) {
    std::printf("format_error\n");
  }
  char buf[8];
  auto r = std::format_to_n(buf, 4, "{}", 123456);
  std::printf("%d %ld\n", (int)r.size, (long)(r.out - buf));
}
'''),
]
