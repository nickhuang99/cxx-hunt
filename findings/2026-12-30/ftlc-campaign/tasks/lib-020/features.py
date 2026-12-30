STD = "c++20"
FEATURES = [
 dict(slug="01-coroutine-coroutine-handle", feature="std::coroutine_handle", paper="P0912R5", page="coroutine/coroutine_handle",
      code=r'''// coroutine/coroutine_handle — Promise specialization: from_promise / promise / done / address / from_address
#include <coroutine>
#include <cstdio>
struct Task {
  struct promise_type {
    int value = 0;
    Task get_return_object() { return Task{std::coroutine_handle<promise_type>::from_promise(*this)}; }
    std::suspend_never initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(int v) { value = v; }
    void unhandled_exception() {}
  };
  std::coroutine_handle<promise_type> h;
  ~Task() { if (h) h.destroy(); }
};
Task make(int v) { co_return v; }
int main() {
  Task t = make(7);
  auto h = t.h;
  std::printf("bool=%d done=%d value=%d nonnull=%d roundtrip=%d selfcmp=%d\n",
              (int)bool(h), (int)h.done(), h.promise().value,
              (int)(h.address() != nullptr),
              (int)(h == std::coroutine_handle<Task::promise_type>::from_address(h.address())),
              (int)(h == t.h));
  return (bool(h) && h.done() && h.promise().value == 7) ? 0 : 1;
}'''),
 dict(slug="02-coroutine-noop-coroutine-promise", feature="std::noop_coroutine_promise", paper="P0912R5", page="coroutine/noop_coroutine_promise",
      code=r'''// coroutine/noop_coroutine_promise — the (empty) promise type of noop coroutines and its handle alias
#include <coroutine>
#include <type_traits>
#include <cstdio>
int main() {
  static_assert(std::is_empty_v<std::noop_coroutine_promise>);
  static_assert(std::is_default_constructible_v<std::noop_coroutine_promise>);
  static_assert(std::is_same_v<std::noop_coroutine_handle,
                               std::coroutine_handle<std::noop_coroutine_promise>>);
  std::noop_coroutine_promise p{};
  (void)p;
  std::noop_coroutine_handle h = std::noop_coroutine();   // a handle referring to the noop coroutine
  std::coroutine_handle<> erased = h;                     // [coroutine.handle.noop.conv]
  std::noop_coroutine_promise& pr = h.promise();           // [coroutine.handle.noop.promise]
  bool ok = (erased.address() == h.address()) && (&pr != nullptr) && !h.done()
            && (h.address() != nullptr);
  std::printf("addr_eq=%d done=%d nonnull=%d\n",
              (int)(erased.address() == h.address()), (int)h.done(),
              (int)(h.address() != nullptr));
  return ok ? 0 : 1;
}'''),
 dict(slug="03-coroutine-noop-coroutine", feature="std::noop_coroutine", paper="P0912R5", page="coroutine/noop_coroutine",
      code=r'''// coroutine/noop_coroutine — returns a noop coroutine handle usable as a continuation sentinel
#include <coroutine>
#include <cstdio>
int main() {
  std::coroutine_handle<> n = std::noop_coroutine();
  std::coroutine_handle<> n2 = std::noop_coroutine();
  bool nonnull = n.address() != nullptr;
  bool same = (n == n2);
  n.resume();          // no-op: must not crash
  std::printf("nonnull=%d stable=%d still=%d\n", (int)nonnull, (int)same, (int)(bool)n);
  return (nonnull && same) ? 0 : 1;
}'''),
 dict(slug="04-coroutine-suspend-never", feature="std::suspend_never", paper="P0912R5", page="coroutine/suspend_never",
      code=r'''// coroutine/suspend_never — await_ready() == true, never suspends
#include <coroutine>
#include <type_traits>
#include <cstdio>
struct P {
  std::suspend_never initial_suspend() noexcept { return {}; }   // eager start
  std::suspend_always final_suspend() noexcept { return {}; }
  void return_void() {}
  void unhandled_exception() {}
};
struct Waiter {
  P get_return_object() { return P{}; }
  std::suspend_never initial_suspend() noexcept { return {}; }
  std::suspend_always final_suspend() noexcept { return {}; }
  void return_void() {}
  void unhandled_exception() {}
  std::suspend_never await_transform(std::suspend_never) noexcept { return {}; }
};
int main() {
  std::suspend_never s{};
  static_assert(std::is_default_constructible_v<std::suspend_never>);
  static_assert(std::is_empty_v<std::suspend_never>);
  static_assert(std::is_trivially_copyable_v<std::suspend_never>);
  bool ready = s.await_ready();
  s.await_suspend(std::coroutine_handle<>{});   // returns void; must not suspend
  s.await_resume();
  std::printf("ready=%d sizeof=%zu\n", (int)ready, sizeof(std::suspend_never));
  return ready ? 0 : 1;
}'''),
 dict(slug="05-coroutine-suspend-always", feature="std::suspend_always", paper="P0912R5", page="coroutine/suspend_always",
      code=r'''// coroutine/suspend_always — await_ready() == false, always suspends; used to manually drive a coroutine
#include <coroutine>
#include <type_traits>
#include <cstdio>
struct Task {
  struct promise_type {
    int value = 0;
    Task get_return_object() { return Task{std::coroutine_handle<promise_type>::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }   // lazy start
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(int v) { value = v; }
    void unhandled_exception() {}
  };
  std::coroutine_handle<promise_type> h;
  ~Task() { if (h) h.destroy(); }
};
Task run() { co_return 42; }
int main() {
  std::suspend_always s{};
  static_assert(!std::is_default_constructible_v<std::suspend_always> == false);
  static_assert(std::is_empty_v<std::suspend_always>);
  bool ready = s.await_ready();
  s.await_suspend(std::coroutine_handle<>{});
  s.await_resume();
  Task t = run();
  bool lazy = !t.h.done();
  t.h.resume();
  int v = t.h.promise().value;
  std::printf("ready=%d lazy=%d value=%d done=%d\n", (int)ready, (int)lazy, v, (int)t.h.done());
  return (!ready && lazy && v == 42) ? 0 : 1;
}'''),
 dict(slug="06-coroutine-coroutine-handle-b", feature="std::coroutine_handle<void> + hash / operator== / operator<=>", paper="P0912R5", page="coroutine/coroutine_handle",
      code=r'''// coroutine/coroutine_handle (2nd page row) — erased handle <void>, null comparison, ordering, std::hash
#include <coroutine>
#include <functional>
#include <cstdio>
int main() {
  std::coroutine_handle<> null_h{};
  std::coroutine_handle<> noop = std::noop_coroutine();
  auto hash_noop = std::hash<std::coroutine_handle<>>{}(noop);
  auto hash_again = std::hash<std::coroutine_handle<>>{}(std::noop_coroutine());
  bool eq_null = (null_h == nullptr);
  bool neq_null = (noop != nullptr);
  bool lt = (null_h < noop) != (noop < null_h);   // operator<=> ordering
  std::printf("null_bool=%d eq_null=%d neq_null=%d hash_same=%d ordered=%d\n",
              (int)bool(null_h), (int)eq_null, (int)neq_null,
              (int)(hash_noop == hash_again), (int)lt);
  return (eq_null && neq_null && hash_noop == hash_again) ? 0 : 1;
}'''),
 dict(slug="07-identifier-import", feature="import (identifier with special meaning, usable as identifier)", paper="P1103R3", page="identifier_with_special_meaning/import",
      code=r'''// identifier with special meaning: import — still a valid identifier in C++20 outside module syntax
#include <cstdio>
struct Config { int import; };
int import = 4;
int use(int import) { return import * 2; }
namespace ns { inline int import = 1; }
int main() {
  Config c{5};
  int local_import = 6;
  std::printf("%d %d %d %d %d\n", import, c.import, use(3), ns::import, local_import);
  if (false) { import = 0; }
  return (import == 4 && c.import == 5 && use(3) == 6 && ns::import == 1 && local_import == 6) ? 0 : 1;
}'''),
 dict(slug="08-identifier-module", feature="module (identifier with special meaning, usable as identifier)", paper="P1103R3", page="identifier_with_special_meaning/module",
      code=r'''// identifier with special meaning: module — still a valid identifier in C++20 outside module syntax
#include <cstdio>
struct S { int module; int operator+(const S& o) const { return module + o.module; } };
int module = 2;
template <class module> int twice(module v) { return v + v; }
int f(int module) { return module - 1; }
int main() {
  S a{10}, b{20};
  std::printf("%d %d %d %d\n", module, a + b, twice(5), f(30));
  return (module == 2 && a + b == 30 && twice(5) == 10 && f(30) == 29) ? 0 : 1;
}'''),
 dict(slug="09-feature-test", feature="feature-testing (__has_cpp_attribute, feature-test macros in C++20)", paper="N/A", page="feature_test",
      code=r'''// feature_test — __has_cpp_attribute + C++20 feature-test macros thresholds
#include <coroutine>
#include <ranges>
#include <concepts>
#include <bit>
#include <cstdio>
int main() {
  int flags = 0;
#if __has_cpp_attribute(nodiscard) >= 201603L
  flags |= 1;
#endif
#if __has_cpp_attribute(maybe_unused) >= 201603L
  flags |= 2;
#endif
#if __has_cpp_attribute(likely) >= 201803L
  flags |= 4;
#endif
#if defined(__cpp_lib_coroutine) && __cpp_lib_coroutine >= 201902L
  flags |= 8;
#endif
#if defined(__cpp_lib_ranges) && __cpp_lib_ranges >= 201911L
  flags |= 16;
#endif
#if defined(__cpp_lib_concepts) && __cpp_lib_concepts >= 202002L
  flags |= 32;
#endif
#if defined(__cpp_lib_bitops) && __cpp_lib_bitops >= 201907L
  flags |= 64;
#endif
  std::printf("flags=%d\n", flags);
  return flags == 127 ? 0 : 1;
}'''),
 dict(slug="10-ranges-input-range", feature="std::ranges::input_range", paper="P0896R4", page="ranges/input_range",
      code=r'''// ranges/input_range — concept checks on a single-pass range and common containers
#include <ranges>
#include <concepts>
#include <vector>
#include <list>
#include <array>
#include <string_view>
#include <cstdio>
struct SinglePassIt {
  using value_type = int; using difference_type = long;
  using iterator_concept = std::input_iterator_tag;
  const int* p{};
  int operator*() const { return *p; }
  SinglePassIt& operator++() { ++p; return *this; }
  void operator++(int) { ++p; }
  bool operator==(const SinglePassIt&) const = default;
};
struct SinglePassRange {
  const int* b; const int* e;
  SinglePassIt begin() const { return {b}; }
  SinglePassIt end() const { return {e}; }
};
int main() {
  static_assert(std::ranges::input_range<SinglePassRange>);
  static_assert(std::ranges::input_range<std::vector<int>>);
  static_assert(std::ranges::input_range<std::list<int>>);
  static_assert(std::ranges::input_range<const std::array<int, 3>&>);
  static_assert(std::ranges::input_range<std::string_view>);
  static_assert(!std::ranges::input_range<int>);
  static_assert(!std::ranges::input_range<int*>);
  static_assert(!std::ranges::forward_range<SinglePassRange>);
  const int a[3] = {1, 2, 3};
  SinglePassRange r{a, a + 3};
  int sum = 0; for (int x : r) sum += x;
  std::printf("sum=%d input_sp=%d fwd_sp=%d input_int=%d input_intp=%d input_vec=%d\n", sum,
              (int)std::ranges::input_range<SinglePassRange>,
              (int)std::ranges::forward_range<SinglePassRange>,
              (int)std::ranges::input_range<int>,
              (int)std::ranges::input_range<int*>,
              (int)std::ranges::input_range<std::vector<int>>);
  return sum == 6 ? 0 : 1;
}'''),
 dict(slug="11-ranges-output-range", feature="std::ranges::output_range", paper="P0896R4", page="ranges/output_range",
      code=r'''// ranges/output_range — mutable containers yes; const ranges and wrong value types no
#include <ranges>
#include <concepts>
#include <vector>
#include <list>
#include <array>
#include <string>
#include <cstdio>
int main() {
  static_assert(std::ranges::output_range<std::vector<int>&, int>);
  static_assert(std::ranges::output_range<std::list<int>&, int>);
  static_assert(std::ranges::output_range<std::array<int, 3>&, int>);
  static_assert(!std::ranges::output_range<const std::vector<int>&, int>);
  static_assert(!std::ranges::output_range<std::vector<int>&, std::string>);
  std::printf("out_vec=%d out_const=%d out_str=%d out_list=%d out_arr=%d out_constarr=%d\n",
              (int)std::ranges::output_range<std::vector<int>&, int>,
              (int)std::ranges::output_range<const std::vector<int>&, int>,
              (int)std::ranges::output_range<std::vector<int>&, std::string>,
              (int)std::ranges::output_range<std::list<int>&, int>,
              (int)std::ranges::output_range<std::array<int, 3>&, int>,
              (int)std::ranges::output_range<const std::array<int, 3>&, int>);
  return 0;
}'''),
 dict(slug="12-ranges-forward-range", feature="std::ranges::forward_range", paper="P0896R4", page="ranges/forward_range",
      code=r'''// ranges/forward_range — forward_list/vector yes, single-pass custom range no
#include <ranges>
#include <concepts>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <string_view>
#include <cstdio>
struct SinglePassIt {
  using value_type = int; using difference_type = long;
  using iterator_concept = std::input_iterator_tag;
  const int* p{};
  int operator*() const { return *p; }
  SinglePassIt& operator++() { ++p; return *this; }
  void operator++(int) { ++p; }
  bool operator==(const SinglePassIt&) const = default;
};
struct SinglePassRange {
  const int *b, *e;
  SinglePassIt begin() const { return {b}; }
  SinglePassIt end() const { return {e}; }
};
int main() {
  static_assert(std::ranges::forward_range<std::forward_list<int>>);
  static_assert(std::ranges::forward_range<std::vector<int>>);
  static_assert(std::ranges::forward_range<std::list<int>>);
  static_assert(std::ranges::forward_range<std::string_view>);
  static_assert(!std::ranges::forward_range<SinglePassRange>);
  static_assert(std::ranges::input_range<SinglePassRange>);
  int arr[3] = {1, 2, 3};
  SinglePassRange r{arr, arr + 3};
  int n = 0; for (auto it = std::ranges::begin(r); it != std::ranges::end(r); ++it) ++n;
  std::printf("n=%d fwd_fl=%d fwd_sp=%d in_sp=%d fwd_vec=%d\n", n,
              (int)std::ranges::forward_range<std::forward_list<int>>,
              (int)std::ranges::forward_range<SinglePassRange>,
              (int)std::ranges::input_range<SinglePassRange>,
              (int)std::ranges::forward_range<std::vector<int>>);
  return n == 3 ? 0 : 1;
}'''),
 dict(slug="13-ranges-bidirectional-range", feature="std::ranges::bidirectional_range", paper="P0896R4", page="ranges/bidirectional_range",
      code=r'''// ranges/bidirectional_range — list yes, forward_list no
#include <ranges>
#include <concepts>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <string_view>
#include <cstdio>
int main() {
  static_assert(std::ranges::bidirectional_range<std::list<int>>);
  static_assert(std::ranges::bidirectional_range<std::vector<int>>);
  static_assert(std::ranges::bidirectional_range<std::array<int, 3>>);
  static_assert(!std::ranges::bidirectional_range<std::forward_list<int>>);
  static_assert(!std::ranges::bidirectional_range<std::string_view> == false);
  std::list<int> l{1, 2, 3};
  auto it = std::ranges::next(l.begin(), 2);
  int v = *it; --it; --it;
  std::printf("v=%d back=%d last=%d bi_list=%d bi_fl=%d bi_vec=%d bi_sv=%d\n", v, *it,
              *std::ranges::prev(std::ranges::end(l)),
              (int)std::ranges::bidirectional_range<std::list<int>>,
              (int)std::ranges::bidirectional_range<std::forward_list<int>>,
              (int)std::ranges::bidirectional_range<std::vector<int>>,
              (int)std::ranges::bidirectional_range<std::string_view>);
  return (v == 3 && *it == 1) ? 0 : 1;
}'''),
 dict(slug="14-ranges-random-access-range", feature="std::ranges::random_access_range", paper="P0896R4", page="ranges/random_access_range",
      code=r'''// ranges/random_access_range — vector/array/deque/string_view yes, list no
#include <ranges>
#include <concepts>
#include <vector>
#include <list>
#include <deque>
#include <array>
#include <string_view>
#include <cstdio>
int main() {
  static_assert(std::ranges::random_access_range<std::vector<int>>);
  static_assert(std::ranges::random_access_range<std::array<int, 3>>);
  static_assert(std::ranges::random_access_range<std::deque<int>>);
  static_assert(std::ranges::random_access_range<std::string_view>);
  static_assert(!std::ranges::random_access_range<std::list<int>>);
  static_assert(std::ranges::contiguous_range<std::vector<int>>);
  std::array<int, 4> a{5, 6, 7, 8};
  auto first = std::ranges::begin(a);
  auto third = first + 2;
  std::printf("third=%d diff=%td cmp=%d ra_vec=%d ra_list=%d ra_deq=%d ra_arr=%d cont_vec=%d\n",
              *third, third - first, (int)(first < third),
              (int)std::ranges::random_access_range<std::vector<int>>,
              (int)std::ranges::random_access_range<std::list<int>>,
              (int)std::ranges::random_access_range<std::deque<int>>,
              (int)std::ranges::random_access_range<std::array<int, 3>>,
              (int)std::ranges::contiguous_range<std::vector<int>>);
  return (*third == 7 && third - first == 2) ? 0 : 1;
}'''),
 dict(slug="15-ranges-common-range", feature="std::ranges::common_range", paper="P0896R4", page="ranges/common_range",
      code=r'''// ranges/common_range — same iterator/sentinel type; a distinct sentinel type makes it false
#include <ranges>
#include <concepts>
#include <vector>
#include <list>
#include <array>
#include <string_view>
#include <cstdio>
struct It {
  using value_type = int; using difference_type = long;
  using iterator_concept = std::forward_iterator_tag;
  const int* p{};
  const int& operator*() const { return *p; }
  It& operator++() { ++p; return *this; }
  It operator++(int) { It t = *this; ++p; return t; }
  bool operator==(const It&) const = default;
};
struct Sent { const int* e{}; };
bool operator==(const It& i, const Sent& s) { return i.p == s.e; }
struct NonCommon {
  const int* b, *e;
  It begin() const { return {b}; }
  Sent end() const { return {e}; }
};
int main() {
  static_assert(std::ranges::common_range<std::vector<int>>);
  static_assert(std::ranges::common_range<std::list<int>>);
  static_assert(std::ranges::common_range<std::array<int, 3>>);
  static_assert(std::ranges::common_range<std::string_view>);
  static_assert(!std::ranges::common_range<NonCommon>);
  static_assert(std::ranges::forward_range<NonCommon>);
  const int a[2] = {9, 10};
  NonCommon nc{a, a + 2};
  int n = 0; for (auto it = std::ranges::begin(nc); it != std::ranges::end(nc); ++it) ++n;
  std::printf("n=%d common_vec=%d common_nc=%d common_list=%d common_sv=%d fwd_nc=%d\n", n,
              (int)std::ranges::common_range<std::vector<int>>, (int)std::ranges::common_range<NonCommon>,
              (int)std::ranges::common_range<std::list<int>>, (int)std::ranges::common_range<std::string_view>,
              (int)std::ranges::forward_range<NonCommon>);
  return n == 2 ? 0 : 1;
}'''),
 dict(slug="16-ranges-viewable-range", feature="std::ranges::viewable_range", paper="P0896R4", page="ranges/viewable_range",
      code=r'''// ranges/viewable_range - lvalue containers and views yes; own container as rvalue per C++20 rule.
// Probe: a view_base-derived type that is move-CONSTRUCTIBLE but NOT movable (no move assignment)
// is NOT a view (view = range && enable_view && movable), so it is NOT a viewable_range.
#include <ranges>
#include <concepts>
#include <vector>
#include <array>
#include <string_view>
#include <cstdio>
struct HalfView : std::ranges::view_base {
  int* b = nullptr; int* e = nullptr;
  int* begin() const { return b; }
  int* end() const { return e; }
  HalfView() = default;
  HalfView(const HalfView&) = delete;
  HalfView(HalfView&&) = default;   // move-constructible; move-assignment not declared
};
int main() {
  static_assert(std::ranges::viewable_range<std::vector<int>&>);
  static_assert(std::ranges::viewable_range<const std::vector<int>&>);
  static_assert(std::ranges::viewable_range<std::vector<int>>);
  static_assert(std::ranges::viewable_range<std::string_view>);
  static_assert(std::ranges::viewable_range<std::ranges::empty_view<int>>);
  static_assert(!std::ranges::viewable_range<int>);
  std::printf("lv=%d rv=%d const_lv=%d plainrange=%d sv=%d emptyview=%d arr_lv=%d\n",
              (int)std::ranges::viewable_range<std::vector<int>&>,
              (int)std::ranges::viewable_range<std::vector<int>>,
              (int)std::ranges::viewable_range<const std::vector<int>&>,
              (int)std::ranges::viewable_range<int>,
              (int)std::ranges::viewable_range<std::string_view>,
              (int)std::ranges::viewable_range<std::ranges::empty_view<int>>,
              (int)std::ranges::viewable_range<std::array<int, 3>&>);
  std::printf("half movable=%d movec=%d view=%d viewable=%d\n",
              (int)std::movable<HalfView>, (int)std::move_constructible<HalfView>,
              (int)std::ranges::view<HalfView>, (int)std::ranges::viewable_range<HalfView>);
  return std::ranges::viewable_range<std::vector<int>&> && !std::ranges::viewable_range<int> ? 0 : 1;
}''',
      note="known #1421 (C++23: view concept omits movable, enable_view accepts a private view_base) — same root cause at -std=c++20: ftlc view=1/viewable=1 for a view_base type with movable=false"),
dict(slug="17-ranges-view-interface", feature="std::ranges::view_interface", paper="P0896R4", page="ranges/view_interface",
      code=r'''// ranges/view_interface — CRTP base supplying empty / operator bool / front / back / operator[] / data / size
#include <ranges>
#include <concepts>
#include <cstddef>
#include <cstdio>
struct Span : std::ranges::view_interface<Span> {
  const int* p = nullptr; std::size_t n = 0;
  Span() = default;
  Span(const int* q, std::size_t k) : p(q), n(k) {}
  const int* begin() const { return p; }
  const int* end() const { return p + n; }
  const int* data() const { return p; }
  std::size_t size() const { return n; }
  const int& front() const { return p[0]; }
  const int& back() const { return p[n - 1]; }
  const int& operator[](std::size_t i) const { return p[i]; }
};
int main() {
  static_assert(std::ranges::view<Span>);
  static_assert(std::ranges::random_access_range<Span>);
  static_assert(std::ranges::sized_range<Span>);
  static_assert(std::ranges::contiguous_range<Span>);
  const int a[] = {3, 1, 4, 1, 5};
  Span s{a, 5}, e{};
  std::printf("size=%zu empty=%d bool=%d emptyview=%d %d front=%d back=%d idx=%d dataok=%d\n",
              s.size(), (int)s.empty(), (int)bool(s), (int)e.empty(), (int)!e,
              s.front(), s.back(), s[2], (int)(s.data() == a));
  return (s.size() == 5 && !s.empty() && e.empty() && s[2] == 4 && *std::ranges::begin(s) == 3) ? 0 : 1;
}'''),
 dict(slug="18-ranges-subrange", feature="std::ranges::subrange", paper="P0896R4", page="ranges/subrange",
      code=r'''// ranges/subrange — iterator/sentinel pair, iterator/size pair, range ctor, get<0>/get<1>, size/empty/advance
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
}'''),
 dict(slug="19-ranges-empty-view", feature="std::ranges::empty_view / std::views::empty", paper="P0896R4", page="ranges/empty_view",
      code=r'''// ranges/empty_view — always-empty view: size 0, begin == end == nullptr, data() == nullptr, views::empty
#include <ranges>
#include <concepts>
#include <cstdio>
int main() {
  std::ranges::empty_view<int> e;
  auto e2 = std::views::empty<int>;
  static_assert(std::ranges::view<std::ranges::empty_view<int>>);
  static_assert(std::ranges::random_access_range<std::ranges::empty_view<int>>);
  static_assert(std::ranges::contiguous_range<std::ranges::empty_view<int>>);
  static_assert(std::ranges::range<decltype(e2)>);
  std::printf("size=%zu empty=%d bool=%d begin_end=%d data_null=%d\n",
              e.size(), (int)e.empty(), (int)bool(e),
              (int)(e.begin() == e.end()), (int)(e.data() == nullptr));
  return (e.size() == 0 && e.begin() == e.end() && e.data() == nullptr && e2.empty()) ? 0 : 1;
}'''),
 dict(slug="20-ranges-single-view", feature="std::ranges::single_view / std::views::single", paper="P0896R4", page="ranges/single_view",
      code=r'''// ranges/single_view — one-element view: begin/end, size 1, front, operator*, views::single, deduction
#include <ranges>
#include <concepts>
#include <cstdio>
#include <utility>
int main() {
  std::ranges::single_view<int> s{42};
  auto s2 = std::views::single(7);
  int seven = *s2.begin();
  static_assert(std::ranges::view<std::ranges::single_view<int>>);
  static_assert(std::ranges::random_access_range<std::ranges::single_view<int>>);
  static_assert(std::ranges::contiguous_range<std::ranges::single_view<int>>);
  static_assert(std::ranges::sized_range<decltype(s2)>);
  std::printf("size=%zu empty=%d bool=%d front=%d star=%d one=%d viewsize=%zu\n",
              s.size(), (int)s.empty(), (int)bool(s), s.front(), *s.begin(), seven, s2.size());
  if (false) { s = std::ranges::single_view<int>{1}; }
  return (s.size() == 1 && s.front() == 42 && *s2.begin() == 7 && !s.empty()) ? 0 : 1;
}'''),
]
