STD = "c++23"
FEATURES = [
 dict(slug="01-is-corresponding-member", feature="std::is_corresponding_member", paper="P0466R5", page="types/is_corresponding_member", verdict_override="支持",
      note="gcc==ftlc cc=0 run=0 identical out '1 1 1 0\\n1 0'; clang 23.1.7 cc=1 because its __has_builtin(__builtin_is_corresponding_member)=0 so gcc16 type_traits.h __has_builtin guard omits it (libstdc++16 header + clang limitation, not a ftlc difference; ftlc also reports __has_builtin=0 yet provides the trait)",
      code=r'''#include <type_traits>
#include <cstdio>
struct Foo { int x; double d; };
struct Bar { int y; double z; };
struct Baz : Foo, Bar {};   // not standard-layout
int main() {
  printf("%d %d %d %d\n",
    (int)std::is_corresponding_member(&Foo::x, &Bar::y),
    (int)std::is_corresponding_member(&Foo::d, &Bar::z),
    (int)std::is_corresponding_member(&Baz::x, &Baz::y),
    (int)std::is_corresponding_member<Baz, Baz, int, int>(&Baz::x, &Baz::y));
  // swapped order / non-layout-compatible pair
  struct C { int a; };
  struct D { float b; };
  printf("%d %d\n",
    (int)std::is_corresponding_member(&Bar::y, &Foo::x),
    (int)std::is_corresponding_member(&C::a, &D::b));
}'''),
 dict(slug="02-is-aggregate", feature="std::is_aggregate", paper="P0017R1", page="types/is_aggregate",
      code=r'''#include <type_traits>
#include <cstdio>
struct A { int x; double y; };
struct B { int x; B(int) : x(0) {} int y; };          // user-provided ctor -> not aggregate
class C { int x; };                                     // private member -> not aggregate
struct D { int x = 1; int y = 2; };                     // NSDMI ok (C++14)
struct E { A a; int arr[2]; };
struct F { F() = default; int x; };                     // user-provided? no, defaulted -> aggregate
int main() {
  printf("%d %d %d %d %d %d\n",
    (int)std::is_aggregate_v<A>, (int)std::is_aggregate_v<B>, (int)std::is_aggregate_v<C>,
    (int)std::is_aggregate_v<D>, (int)std::is_aggregate_v<E>, (int)std::is_aggregate_v<F>);
}'''),
 dict(slug="03-iota", feature="std::iota", paper="N/A", page="algorithm/iota",
      code=r'''#include <numeric>
#include <vector>
#include <cstdio>
int main() {
  std::vector<int> v(5);
  std::iota(v.begin(), v.end(), -2);
  printf("%d %d %d\n", v.front(), v.back(), (int)v.size());
  int a[4] = {};
  std::iota(a, a + 4, 10);          // returns void
  printf("%d %d %d\n", a[0], a[3], (int)(sizeof(a)/sizeof(a[0])));
  // value type different from element type (long long start into int array)
  long long big[3] = {};
  std::iota(big, big + 3, 1000000000000LL);
  printf("%lld %lld\n", big[0], big[2]);
}'''),
 dict(slug="04-ranges-lexicographical-compare", feature="std::ranges::lexicographical_compare", paper="P0896R4", page="algorithm/ranges/lexicographical_compare",
      code=r'''#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
  std::vector<int> a{1, 2, 3}, b{1, 2, 4}, c{1, 2}, d{1, 2, 3};
  printf("%d %d %d %d\n",
    (int)std::ranges::lexicographical_compare(a, b),
    (int)std::ranges::lexicographical_compare(b, a),
    (int)std::ranges::lexicographical_compare(c, d),
    (int)std::ranges::lexicographical_compare(a, d));
  // projection: compare negated values -> b < a
  auto neg = [](int x) { return -x; };
  printf("%d %d\n",
    (int)std::ranges::lexicographical_compare(a, b, std::ranges::less{}, neg, neg),
    (int)std::ranges::lexicographical_compare(b, a, std::ranges::less{}, neg, neg));
  // four-iterator overload on raw pointers
  const char* s1 = "abc"; const char* s2 = "abd";
  printf("%d\n", (int)std::ranges::lexicographical_compare(s1, s1 + 3, s2, s2 + 3));
}'''),
 dict(slug="05-ranges-min-max-result", feature="std::ranges::min_max_result", paper="P0896R4", page="algorithm/ranges/return_types/min_max_result",
      code=r'''#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
  std::ranges::min_max_result<int> r{3, 9};
  printf("%d %d\n", r.min, r.max);
  auto [lo, hi] = r;
  printf("%d %d\n", lo, hi);
  std::ranges::min_max_result<int> m = std::ranges::minmax(5, 2);
  printf("%d %d\n", m.min, m.max);
  std::vector<int> v{4, 1, 7, 1};
  auto mm = std::ranges::minmax_element(v);
  printf("%d %d %d %d\n", *mm.min, *mm.max, mm.min - v.begin(), mm.max - v.begin());
  // value-range overload: minmax on an initializer_list
  auto il = std::ranges::minmax({8, 3, 6});
  printf("%d %d\n", il.min, il.max);
}'''),
 dict(slug="06-ranges-min-max-result-b", feature="std::ranges::min_max_result (duplicate page occurrence)", paper="P0896R4", page="algorithm/ranges/return_types/min_max_result",
      note="DUPLICATE of 05-ranges-min-max-result (page listed twice in batch matrix)",
      code=r'''#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
  std::ranges::min_max_result<int> r{3, 9};
  printf("%d %d\n", r.min, r.max);
  auto [lo, hi] = r;
  printf("%d %d\n", lo, hi);
  std::ranges::min_max_result<int> m = std::ranges::minmax(5, 2);
  printf("%d %d\n", m.min, m.max);
  std::vector<int> v{4, 1, 7, 1};
  auto mm = std::ranges::minmax_element(v);
  printf("%d %d %d %d\n", *mm.min, *mm.max, mm.min - v.begin(), mm.max - v.begin());
  // value-range overload: minmax on an initializer_list
  auto il = std::ranges::minmax({8, 3, 6});
  printf("%d %d\n", il.min, il.max);
}'''),
 dict(slug="07-ranges-in-out-result", feature="std::ranges::in_out_result", paper="P0896R4", page="algorithm/ranges/return_types/in_out_result",
      code=r'''#include <algorithm>
#include <cstdio>
#include <vector>
int main() {
  int src[3] = {1, 2, 3}, dst[3] = {0, 0, 0};
  auto res = std::ranges::copy(src, dst);
  printf("%td %td\n", res.in - src, res.out - dst);
  auto [in, out] = res;                 // in == past-the-end of src: compare, do not dereference
  printf("%td %d\n", in - src, *(out - 1));
  std::ranges::in_out_result<const int*, int*> r2{&src[0], &dst[1]};
  printf("%d %d\n", *r2.in, *r2.out);
  // transform with output iterator returns in_out_result too
  int sq[3] = {};
  auto r3 = std::ranges::transform(std::vector<int>{2, 3, 4}, sq, [](int x){ return x * x; });
  printf("%td %d\n", r3.out - sq, sq[2]);
}'''),
 dict(slug="08-feature-test", feature="feature testing (__has_include / __has_cpp_attribute / __has_builtin)", paper="P0098R0", page="feature_test",
      code=r'''#include <cstdio>
#include <version>
int main() {
#if defined(__has_include) && __has_include(<version>)
  printf("has_include_version=1\n");
#else
  printf("has_include_version=0\n");
#endif
#if defined(__has_include) && __has_include(<coroutine>)
  printf("has_include_coroutine=1\n");
#else
  printf("has_include_coroutine=0\n");
#endif
#if defined(__has_cpp_attribute) && __has_cpp_attribute(nodiscard) >= 201603L
  printf("has_nodiscard=1\n");
#else
  printf("has_nodiscard=0\n");
#endif
#if defined(__has_cpp_attribute) && __has_cpp_attribute(deprecated) >= 201309L
  printf("has_deprecated=1\n");
#else
  printf("has_deprecated=0\n");
#endif
#if defined(__has_cpp_attribute) && __has_cpp_attribute(no_such_attr_xyz)
  printf("unknown_attr=nonzero\n");
#else
  printf("unknown_attr=0\n");
#endif
#ifdef __cpp_lib_concepts
  printf("lib_concepts=1\n");
#else
  printf("lib_concepts=0\n");
#endif
}'''),
 dict(slug="09-concepts", feature="<concepts> core concepts (same_as/derived_from/convertible_to/common_reference_with/integral/assignable_from/swappable/movable/copyable/semiregular/regular/invocable/predicate/relation/strict_weak_order)", paper="P0898R3", page="concepts",
      code=r'''#include <concepts>
#include <functional>
#include <type_traits>
#include <cstdio>
template<class T> concept Number = std::integral<T> && !std::same_as<std::remove_cv_t<T>, bool>;
template<Number T> T twice(T v) { return v + v; }
struct Base {};
struct Der : Base {};
struct S { int v; bool operator==(const S&) const = default; };
auto cmp = [](int a, int b) { return a < b; };
auto pred = [](int a) { return a > 0; };
static_assert(std::regular<S>);
static_assert(std::semiregular<S>);
static_assert(std::copyable<int> && std::movable<int>);
static_assert(std::derived_from<Der, Base> && !std::derived_from<Base, Der>);
static_assert(std::convertible_to<int, long> && !std::convertible_to<long, int&>);
static_assert(std::common_reference_with<int&, int&>);
static_assert(std::assignable_from<int&, int>);
static_assert(std::swappable<int> && std::swappable_with<int&, int&>);
static_assert(std::invocable<decltype(cmp), int, int>);
static_assert(std::predicate<decltype(pred), int>);
static_assert(std::relation<decltype(cmp), int, int>);
static_assert(std::strict_weak_order<decltype(cmp), int, int>);
static_assert(std::equivalence_relation<std::equal_to<>, int, int>);
int main() {
  printf("%d %d %d %d\n", twice(21), (int)std::signed_integral<long>,
         (int)std::unsigned_integral<int>, (int)std::derived_from<Der, Base>);
}'''),
 dict(slug="10-ranges", feature="<ranges> overview (views::filter/transform/iota/take pipe syntax, ranges::distance/size/begin, subrange)", paper="P0896R4", page="ranges",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main() {
  auto const ints = {0, 1, 2, 3, 4, 5};
  auto even = [](int i) { return 0 == i % 2; };
  auto square = [](int i) { return i * i; };
  int s = 0;
  for (int i : ints | std::views::filter(even) | std::views::transform(square)) { s += i; printf("%d ", i); }
  printf("sum=%d\n", s);
  std::vector<int> v{5, 1, 4};
  printf("%d %d %d\n", (int)std::ranges::distance(v), std::ranges::begin(v)[0], (int)std::ranges::size(v));
  std::ranges::subrange sub(v.begin() + 1, v.end());
  printf("%d %d\n", *sub.begin(), (int)sub.size());
  int c = 0;
  for (int i : std::views::iota(1, 5) | std::views::take(2)) c += i;
  printf("%d\n", c);
  // views::counted over a raw pointer
  int raw[4] = {7, 8, 9, 10};
  int t = 0;
  for (int x : std::views::counted(raw + 1, 2)) t += x;
  printf("%d\n", t);
}'''),
 dict(slug="11-constexpr-iterator", feature="ConstexprIterator (std::array / string_view / span iterators in constant evaluation)", paper="P0896R4", page="named_req/ConstexprIterator",
      code=r'''#include <array>
#include <cstdio>
#include <span>
#include <string_view>
constexpr int sum_arr() {
  std::array<int, 4> a{1, 2, 3, 4};
  int s = 0;
  for (auto it = a.begin(); it != a.end(); ++it) s += *it;
  return s;
}
constexpr int sv_second() {
  std::string_view sv = "xyz";
  return sv.begin()[1];
}
constexpr int span_sum() {
  int arr[3] = {1, 2, 3};
  std::span<int, 3> sp(arr);
  int s = 0;
  for (auto it = sp.begin(); it != sp.end(); ++it) s += *it;
  return s;
}
constexpr int arr_rbegin_val() {
  std::array<int, 3> a{4, 5, 6};
  auto it = a.end(); --it;
  return *it;
}
static_assert(sum_arr() == 10);
static_assert(sv_second() == 'y');
static_assert(span_sum() == 6);
static_assert(arr_rbegin_val() == 6);
int main() { printf("%d %d %d %d\n", sum_arr(), sv_second(), span_sum(), arr_rbegin_val()); }'''),
 dict(slug="12-basic-formatter", feature="BasicFormatter (std::formatter user specialisation: parse + format)", paper="P0645R10", page="named_req/BasicFormatter",
      code=r'''#include <format>
#include <string>
#include <cstdio>
struct Point { int x, y; };
template<> struct std::formatter<Point> {
  bool upper = false;
  constexpr auto parse(std::format_parse_context& ctx) {
    auto it = ctx.begin();
    for (; it != ctx.end() && *it != '}'; ++it) { if (*it == 'u') upper = true; }
    return it;
  }
  auto format(const Point& p, std::format_context& ctx) const {
    if (upper) return std::format_to(ctx.out(), "<{},{}>", p.x, p.y);
    return std::format_to(ctx.out(), "({},{})", p.x, p.y);
  }
};
int main() {
  printf("%s|%s|%s\n", std::format("{}", Point{1, 2}).c_str(),
         std::format("{:u}", Point{3, 4}).c_str(),
         std::format("p={}", Point{-1, 0}).c_str());
}'''),
 dict(slug="13-formatter", feature="Formatter (two-argument format(arg, ctx) overload, const and non-const arg)", paper="P0645R10", page="named_req/Formatter",
      code=r'''#include <format>
#include <string>
#include <cstdio>
struct Box { int v; };
template<> struct std::formatter<Box> {
  int width = 0;
  constexpr auto parse(std::format_parse_context& ctx) {
    auto it = ctx.begin();
    if (it != ctx.end() && *it >= '0' && *it <= '9') { width = *it - '0'; ++it; }
    return it;
  }
  template<class FmtCtx> auto format(const Box& b, FmtCtx& ctx) const {
    if (width) return std::format_to(ctx.out(), "{:>{}}", b.v, width);
    return std::format_to(ctx.out(), "{}", b.v);
  }
  template<class FmtCtx> auto format(Box& b, FmtCtx& ctx) const {
    return format(static_cast<const Box&>(b), ctx);
  }
};
int main() {
  Box b{7};
  const Box cb{3};
  printf("%s|%s|%s\n", std::format("{:4}", b).c_str(), std::format("{}", cb).c_str(),
         std::format("[{:2}]", Box{11}).c_str());
}'''),
 dict(slug="14-range-adaptor-object", feature="RangeAdaptorObject (calls on const/moved adaptor objects are equivalent; bound closure)", paper="P0896R4", page="named_req/RangeAdaptorObject",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
#include <utility>
int main() {
  std::vector<int> v{1, 2, 3, 4};
  auto sq = [](int x) { return x * x; };
  auto tr = std::views::transform;
  auto r1 = tr(v, sq);
  auto r2 = std::views::transform(sq)(v);
  const auto& ctr = tr;
  auto r3 = ctr(v, sq);
  std::vector<int> v2{1, 2, 3, 4};
  auto r4 = std::move(tr)(v2, sq);   // move the ADAPTOR, not the range
  int s = 0;
  for (int x : r1) s += x; printf("%d", s);
  s = 0;
  for (int x : r2) s += x; printf(" %d", s);
  s = 0;
  for (int x : r3) s += x; printf(" %d", s);
  s = 0;
  for (int x : r4) s += x; printf(" %d\n", s);
  // adaptor applied to a view, and ::filter closure with bound predicate
  auto odd = std::views::filter([](int x) { return x % 2 != 0; });
  auto r5 = std::views::iota(1, 6) | odd | std::views::transform(sq);
  for (int x : r5) printf("%d ", x);
  printf("\n");
}'''),
 dict(slug="15-range-adaptor-closure-object", feature="RangeAdaptorClosureObject (std::ranges::range_adaptor_closure CRTP + operator| chaining)", paper="P2387R3", page="named_req/RangeAdaptorClosureObject",
      code=r'''#include <ranges>
#include <cstdio>
#include <utility>
struct Twice : std::ranges::range_adaptor_closure<Twice> {
  template<std::ranges::viewable_range R>
  auto operator()(R&& r) const {
    return std::views::transform(std::forward<R>(r), [](int x) { return x * 2; });
  }
};
struct TakeN : std::ranges::range_adaptor_closure<TakeN> {
  int n;
  explicit TakeN(int k) : n(k) {}
  template<std::ranges::viewable_range R>
  auto operator()(R&& r) const {
    return std::views::take(std::forward<R>(r), n);
  }
};
int main() {
  for (int x : std::views::iota(1, 6) | Twice{} | TakeN{2}) printf("%d ", x);
  printf("\n");
  auto chain = TakeN{3} | Twice{};
  for (int x : std::views::iota(1, 10) | chain) printf("%d ", x);
  printf("\n");
  // closure applied directly to a range (f(R) == R | f)
  auto c = Twice{};
  for (int x : c(std::views::iota(1, 4))) printf("%d ", x);
  printf("\n");
}'''),
 dict(slug="16-utility-feature-test", feature="library feature-test macros in <version> (__cpp_lib_concepts / __cpp_lib_ranges / __cpp_lib_integer_comparison_functions)", paper="N/A", page="utility/feature_test",
      note="KNOWN #701 (no new issue): __cpp_lib_concepts 202002 (gcc/clang 202207), __cpp_lib_ranges 201911 (gcc/clang 202302); __cpp_lib_integer_comparison_functions 202002 identical 3-way; dedup-search.txt",
      code=r'''#include <version>
#include <cstdio>
int main() {
#ifdef __cpp_lib_concepts
  printf("concepts=%ld\n", (long)__cpp_lib_concepts);
#else
  printf("concepts=missing\n");
#endif
#ifdef __cpp_lib_ranges
  printf("ranges=%ld\n", (long)__cpp_lib_ranges);
#else
  printf("ranges=missing\n");
#endif
#ifdef __cpp_lib_integer_comparison_functions
  printf("intcmp=%ld\n", (long)__cpp_lib_integer_comparison_functions);
#else
  printf("intcmp=missing\n");
#endif
#ifdef __cpp_lib_constexpr_type_traits
  printf("constexpr_tt=%ld\n", (long)__cpp_lib_constexpr_type_traits);
#else
  printf("constexpr_tt=missing\n");
#endif
}'''),
 dict(slug="17-is-constant-evaluated", feature="std::is_constant_evaluated", paper="P0595R2", page="types/is_constant_evaluated",
      code=r'''#include <type_traits>
#include <cstdio>
constexpr int f(int n) {
  if (std::is_constant_evaluated()) return n * 2;
  return n + 100;
}
constexpr int a = f(5);
static_assert(f(5) == 10);
int main() {
  int b = f(5);
  printf("%d %d %d\n", a, b, (int)std::is_constant_evaluated());
  auto g = []() constexpr { if (std::is_constant_evaluated()) return 1; else return 2; };
  static_assert(g() == 1);
  printf("%d\n", g());
}'''),
 dict(slug="18-in-range", feature="std::in_range", paper="P0586R2", page="utility/in_range",
      code=r'''#include <utility>
#include <cstdio>
#include <cstdint>
int main() {
  printf("%d %d %d %d %d\n",
    (int)std::in_range<std::size_t>(-1),
    (int)std::in_range<std::size_t>(42),
    (int)std::in_range<int>(std::int64_t(5)),
    (int)std::in_range<int>(std::int64_t(1) << 40),
    (int)std::in_range<unsigned char>(255));
  printf("%d %d %d\n",
    (int)std::in_range<int>(-1),
    (int)std::in_range<unsigned>(0),
    (int)std::in_range<short>(40000));
}'''),
 dict(slug="19-ranges-swap", feature="std::ranges::swap (arrays, ADL swap, heterogeneous element swap, swappable concepts)", paper="P0896R4", page="utility/ranges/swap",
      note="NEW candidate -> issue-draft.md (dedup 0): ftlc rejects ranges::swap(IntLike[3], int[3]) ([range.swap]/4 heterogeneous array swap); single-element heterogeneous swap works; also fails at -std=c++20",
      code=r'''#include <ranges>
#include <concepts>
#include <cstdio>
namespace N {
  struct IntLike {
    int v;
    friend void swap(IntLike& a, IntLike& b) noexcept { int t = a.v; a.v = b.v; b.v = t; }
    friend void swap(IntLike& a, int& b) noexcept { int t = a.v; a.v = b; b = t; }
    friend void swap(int& a, IntLike& b) noexcept { swap(b, a); }
  };
}
int main() {
  int a[3] = {1, 2, 3}, b[3] = {4, 5, 6};
  std::ranges::swap(a, b);
  printf("%d %d %d %d\n", a[0], a[2], b[0], b[2]);
  N::IntLike g1[3]{{1}, {2}, {3}};
  int g2[3] = {4, 5, 6};
  std::ranges::swap(g1, g2);  // heterogeneous array swap
  printf("%d %d %d %d\n", g1[0].v, g1[2].v, g2[0], g2[2]);
  int h1 = 27, h2 = 28;
  std::ranges::swap(h1, h2);
  printf("%d %d\n", h1, h2);
  static_assert(std::swappable<int>);
  static_assert(std::swappable_with<int&, int&>);
  static_assert(std::swappable<N::IntLike>);
}'''),
 dict(slug="20-coroutine-traits", feature="std::coroutine_traits (user specialisation gives the promise type of a tag return type)", paper="P0912R5", page="coroutine/coroutine_traits",
      code=r'''#include <coroutine>
#include <type_traits>
#include <cstdio>
#include <cstdlib>
struct Tag {};
static std::coroutine_handle<> g_handle;
struct MyPromise {
  int value = 0;
  MyPromise() { g_handle = std::coroutine_handle<MyPromise>::from_promise(*this); }
  Tag get_return_object() { return Tag{}; }
  std::suspend_never initial_suspend() noexcept { return {}; }
  std::suspend_always final_suspend() noexcept { return {}; }
  void return_value(int v) { value = v; }
  void unhandled_exception() { std::abort(); }
};
namespace std {
template<class... Args>
struct coroutine_traits<Tag, Args...> { using promise_type = MyPromise; };
}
Tag compute(int x) { co_return x * 2; }
static_assert(std::is_same_v<std::coroutine_traits<Tag, int>::promise_type, MyPromise>);
int main() {
  Tag t = compute(21); (void)t;
  std::coroutine_handle<MyPromise> h = std::coroutine_handle<MyPromise>::from_address(g_handle.address());
  printf("%d %d\n", (int)h.done(), h.promise().value);
  h.destroy();
}'''),
]
