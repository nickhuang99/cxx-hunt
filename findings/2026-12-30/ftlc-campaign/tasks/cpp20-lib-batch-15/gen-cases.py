# generator: writes case.cpp for the 20 iterator features of cpp20-lib-batch-15 (run from this dir)
import os

COMMON = r'''
#include <iterator>
#include <concepts>
#include <type_traits>
#include <cstdio>
#include <cstddef>
#include <vector>
#include <list>
#include <forward_list>
#include <string>
#include <algorithm>
#include <ranges>
#include <utility>
'''

cases = {}

cases['01-indirect_binary_predicate'] = ('indirect_binary_predicate', r'''
// indirect_binary_predicate<F,I1,I2>: F callable on all 4 combinations of
// (indirect-value-t, iter_reference_t) pairs of I1 and I2, result boolean-testable.
struct VoidPred { void operator()(int&, int&) const {} };
struct ByVal {
  using value_type = int; using difference_type = std::ptrdiff_t;
  int operator*() const { return 1; }
  ByVal& operator++() { return *this; }
  ByVal operator++(int) { return *this; }
};
// callable only on the SAME category (both lvalue refs or both prvalues), NOT on the mixed
// (int&,int) / (int,int&) — which [iterator.concept.indirectbinarypred] requires for ByVal
// (indirect-value-t<ByVal> = iter_value_t<ByVal>& = int&, iter_reference_t<ByVal> = int)
struct Pure {
  template<class A, class B> requires (std::is_lvalue_reference_v<A> == std::is_lvalue_reference_v<B>)
  bool operator()(A&&, B&&) const { return true; }
};
template<class F,class A,class B> constexpr bool ibp = std::indirect_binary_predicate<F,A,B>;
int main(){
  std::printf("less_ptr=%d vpred=%d pure_int=%d pure_byval=%d\n",
    (int)ibp<std::ranges::less, int*, int*>,
    (int)ibp<VoidPred, int*, int*>,
    (int)ibp<Pure, int*, int*>,
    (int)ibp<Pure, ByVal, ByVal>);
  static_assert(std::indirect_binary_predicate<std::ranges::less, int*, int*>);
  static_assert(!std::indirect_binary_predicate<VoidPred, int*, int*>);
  return 0;
}
''')

cases['02-indirect_equivalence_relation'] = ('indirect_equivalence_relation', r'''
// indirect_equivalence_relation: equivalence relation F over all 4 value/reference combinations.
struct VoidPred { void operator()(int&, int&) const {} };
struct ByVal {
  using value_type = int; using difference_type = std::ptrdiff_t;
  int operator*() const { return 1; }
  ByVal& operator++() { return *this; }
  ByVal operator++(int) { return *this; }
};
struct Pure {
  template<class A, class B> requires (std::is_lvalue_reference_v<A> == std::is_lvalue_reference_v<B>)
  bool operator()(A&&, B&&) const { return true; }
};
template<class F,class A,class B> constexpr bool ier = std::indirect_equivalence_relation<F,A,B>;
int main(){
  std::printf("eq_ptr=%d vpred=%d pure_int=%d pure_byval=%d\n",
    (int)ier<std::ranges::equal_to, int*, int*>,
    (int)ier<VoidPred, int*, int*>,
    (int)ier<Pure, int*, int*>,
    (int)ier<Pure, ByVal, ByVal>);
  static_assert(std::indirect_equivalence_relation<std::ranges::equal_to, int*, int*>);
  static_assert(!std::indirect_equivalence_relation<VoidPred, int*, int*>);
  return 0;
}
''')

cases['03-indirect_strict_weak_order'] = ('indirect_strict_weak_order', r'''
// indirect_strict_weak_order: strict weak ordering over all 4 value/reference combinations.
struct VoidPred { void operator()(int&, int&) const {} };
struct ByVal {
  using value_type = int; using difference_type = std::ptrdiff_t;
  int operator*() const { return 1; }
  ByVal& operator++() { return *this; }
  ByVal operator++(int) { return *this; }
};
struct Pure {
  template<class A, class B> requires (std::is_lvalue_reference_v<A> == std::is_lvalue_reference_v<B>)
  bool operator()(A&&, B&&) const { return true; }
};
template<class F,class A,class B> constexpr bool isw = std::indirect_strict_weak_order<F,A,B>;
int main(){
  std::printf("less_ptr=%d less_ptr_long=%d vpred=%d pure_int=%d pure_byval=%d\n",
    (int)isw<std::ranges::less, int*, int*>,
    (int)isw<std::ranges::less, int*, long*>,
    (int)isw<VoidPred, int*, int*>,
    (int)isw<Pure, int*, int*>,
    (int)isw<Pure, ByVal, ByVal>);
  static_assert(std::indirect_strict_weak_order<std::ranges::less, int*, int*>);
  static_assert(!std::indirect_strict_weak_order<VoidPred, int*, int*>);
  return 0;
}
''')

cases['04-indirectly_movable'] = ('indirectly_movable', r'''
// indirectly_movable<In,Out>: directly move *in into *out (rvalue reference written).
struct ByVal {
  using value_type = int; using difference_type = std::ptrdiff_t;
  int operator*() const { return 1; }
  ByVal& operator++() { return *this; }
  ByVal operator++(int) { return *this; }
};
template<class A,class B> constexpr bool im = std::indirectly_movable<A,B>;
int main(){
  std::printf("pi=%d pc=%d byval=%d\n",
    (int)im<int*, int*>, (int)im<int*, const int*>, (int)im<ByVal, int*>);
  static_assert(std::indirectly_movable<int*, int*>);
  static_assert(!std::indirectly_movable<int*, const int*>);
  return 0;
}
''')

cases['05-indirectly_movable_storable'] = ('indirectly_movable_storable', r'''
// indirectly_movable_storable: move via an intermediate object (iter_value_t<In> obj(iter_move(i))).
struct ByVal {
  using value_type = int; using difference_type = std::ptrdiff_t;
  int operator*() const { return 1; }
  ByVal& operator++() { return *this; }
  ByVal operator++(int) { return *this; }
};
struct NoMove {
  NoMove() = default; NoMove(const NoMove&) = default;
  NoMove& operator=(const NoMove&) = default;
  NoMove(NoMove&&) = delete; NoMove& operator=(NoMove&&) = delete;
};
struct NoMoveIt {
  using value_type = NoMove; using difference_type = std::ptrdiff_t;
  NoMove& operator*() const;
  NoMoveIt& operator++();
  NoMoveIt operator++(int);
};
template<class A,class B> constexpr bool ims = std::indirectly_movable_storable<A,B>;
int main(){
  std::printf("pi=%d pc=%d byval=%d nomove=%d\n",
    (int)ims<int*, int*>, (int)ims<int*, const int*>, (int)ims<ByVal, int*>, (int)ims<NoMoveIt, int*>);
  static_assert(std::indirectly_movable_storable<int*, int*>);
  static_assert(!std::indirectly_movable_storable<int*, const int*>);
  return 0;
}
''')

cases['06-indirectly_copyable'] = ('indirectly_copyable', r'''
// indirectly_copyable<In,Out>: directly copy *in into *out (iter_reference_t<In> written).
struct ByVal {
  using value_type = int; using difference_type = std::ptrdiff_t;
  int operator*() const { return 1; }
  ByVal& operator++() { return *this; }
  ByVal operator++(int) { return *this; }
};
template<class A,class B> constexpr bool ic = std::indirectly_copyable<A,B>;
int main(){
  std::printf("pi=%d pc=%d byval=%d backins=%d\n",
    (int)ic<int*, int*>, (int)ic<int*, const int*>, (int)ic<ByVal, int*>,
    (int)ic<int*, std::back_insert_iterator<std::vector<int>>>);
  static_assert(std::indirectly_copyable<int*, int*>);
  static_assert(!std::indirectly_copyable<int*, const int*>);
  return 0;
}
''')

cases['07-indirectly_copyable_storable'] = ('indirectly_copyable_storable', r'''
// indirectly_copyable_storable: copy via an intermediate object; requires copyable value type.
struct NoCopy {
  NoCopy() = default; NoCopy(const NoCopy&) = delete;
  NoCopy& operator=(const NoCopy&) = delete;
  NoCopy(NoCopy&&) = default; NoCopy& operator=(NoCopy&&) = default;
};
struct NoCopyIt {
  using value_type = NoCopy; using difference_type = std::ptrdiff_t;
  NoCopy& operator*() const;
  NoCopyIt& operator++();
  NoCopyIt operator++(int);
};
template<class A,class B> constexpr bool ics = std::indirectly_copyable_storable<A,B>;
int main(){
  std::printf("pi=%d pc=%d nocopy=%d\n",
    (int)ics<int*, int*>, (int)ics<int*, const int*>, (int)ics<NoCopyIt, int*>);
  static_assert(std::indirectly_copyable_storable<int*, int*>);
  static_assert(!std::indirectly_copyable_storable<int*, const int*>);
  return 0;
}
''')

cases['08-indirectly_swappable'] = ('indirectly_swappable', r'''
// indirectly_swappable<I1,I2>: ranges::iter_swap(i1,i1),(i1,i2),(i2,i1),(i2,i2) all valid.
struct NoSwap {
  int v = 0;
};
struct NoSwapIt {
  using value_type = NoSwap; using difference_type = std::ptrdiff_t;
  NoSwap* p = nullptr;
  NoSwap& operator*() const { return *p; }
  NoSwapIt& operator++() { ++p; return *this; }
  NoSwapIt operator++(int) { auto t = *this; ++p; return t; }
  bool operator==(const NoSwapIt&) const = default;
};
template<class A,class B = A> constexpr bool isw = std::indirectly_swappable<A,B>;
int main(){
  std::printf("pp=%d pc=%d pi_long=%d noswap=%d\n",
    (int)isw<int*>, (int)isw<int*, const int*>, (int)isw<int*, long*>, (int)isw<NoSwapIt>);
  static_assert(std::indirectly_swappable<int*>);
  static_assert(!std::indirectly_swappable<int*, const int*>);
  return 0;
}
''')

cases['09-indirectly_comparable'] = ('indirectly_comparable', r'''
// indirectly_comparable<I1,I2,Comp,Proj1,Proj2>: pred on projected dereference results.
struct S { int k; long n; };
struct VoidCmp { void operator()(int&, int&) const {} };
template<class A,class B,class C,class P1=std::identity,class P2=std::identity> constexpr bool icmp =
  std::indirectly_comparable<A,B,C,P1,P2>;
struct ToLong { long operator()(int x) const { return x; } };
int main(){
  std::printf("pi=%d ps_proj=%d void=%d tolong=%d ptrlong=%d\n",
    (int)icmp<int*, int*, std::ranges::less>,
    (int)icmp<S*, S*, std::ranges::less, decltype(&S::k), decltype(&S::k)>,
    (int)icmp<int*, int*, VoidCmp>,
    (int)icmp<int*, int*, std::ranges::less, ToLong, ToLong>,
    (int)icmp<int*, long*, std::ranges::less>);
  static_assert(std::indirectly_comparable<int*, int*, std::ranges::less>);
  static_assert(!std::indirectly_comparable<int*, int*, VoidCmp>);
  return 0;
}
''')

cases['10-permutable'] = ('permutable', r'''
// permutable<I>: forward_iterator + indirectly_movable_storable<I,I> + indirectly_swappable<I,I>.
struct MoveOnly {
  int v = 0;
  MoveOnly() = default; MoveOnly(const MoveOnly&) = delete; MoveOnly& operator=(const MoveOnly&) = delete;
  MoveOnly(MoveOnly&&) = default; MoveOnly& operator=(MoveOnly&&) = default;
};
template<class I> constexpr bool pm = std::permutable<I>;
int main(){
  std::printf("pi=%d plist=%d pflist=%d pc=%d vm=%d\n",
    (int)pm<int*>, (int)pm<std::list<int>::iterator>, (int)pm<std::forward_list<int>::iterator>,
    (int)pm<const int*>, (int)pm<std::vector<MoveOnly>::iterator>);
  static_assert(std::permutable<int*>);
  static_assert(!std::permutable<const int*>);
  return 0;
}
''')

cases['11-mergeable'] = ('mergeable', r'''
// mergeable<I1,I2,Out,Comp,Proj1,Proj2>: merge two inputs into one output under a strict weak order.
struct S { int k; };
struct BadCmp { void operator()(int&, int&) const {} };
template<class A,class B,class O,class C=std::ranges::less,class P1=std::identity,class P2=std::identity>
constexpr bool mg = std::mergeable<A,B,O,C,P1,P2>;
int main(){
  std::printf("pi=%d pco=%d proj=%d badcmp=%d\n",
    (int)mg<int*, int*, int*>, (int)mg<int*, int*, const int*>,
    (int)mg<S*, S*, S*, std::ranges::less, decltype(&S::k), decltype(&S::k)>,
    (int)mg<int*, int*, int*, BadCmp>);
  static_assert(std::mergeable<int*, int*, int*>);
  static_assert(!std::mergeable<int*, int*, const int*>);
  return 0;
}
''')

cases['12-sortable'] = ('sortable', r'''
// sortable<I,Comp,Proj>: permutable<I> + indirect_strict_weak_order<Comp, projected<I,Proj>>.
struct S { int k; };
struct MoveOnly {
  int v = 0;
  MoveOnly() = default; MoveOnly(const MoveOnly&) = delete; MoveOnly& operator=(const MoveOnly&) = delete;
  MoveOnly(MoveOnly&&) = default; MoveOnly& operator=(MoveOnly&&) = default;
};
struct BadCmp { void operator()(int&, int&) const {} };
template<class I,class C=std::ranges::less,class P=std::identity> constexpr bool st = std::sortable<I,C,P>;
int main(){
  std::printf("pi=%d plist=%d ps=%d proj=%d pc=%d badcmp=%d\n",
    (int)st<int*>, (int)st<std::list<int>::iterator>, (int)st<S*>,
    (int)st<S*, std::ranges::less, decltype(&S::k)>, (int)st<const int*>, (int)st<int*, BadCmp>);
  static_assert(std::sortable<int*>);
  static_assert(!std::sortable<const int*>);
  return 0;
}
''')

cases['13-indirect_result_t'] = ('indirect_result_t', r'''
// indirect_result_t<F, Is...> = invoke_result_t<F, iter_reference_t<Is>...>.
struct Fn {
  long operator()(const int&) { return 0; }
  int operator()(int&&) { return 0; }
  short operator()(int, int) const { return 0; }
  int& operator()(const float) { static int x; return x; }
  void operator()(int[8]) {}
};
struct NoInv { int x; };
template<class F,class... I> concept has_irt = requires { typename std::indirect_result_t<F, I...>; };
int main(){
  std::printf("cint=%d mv=%d cfn=%d cfloat=%d pp=%d noptr=%d noinv=%d\n",
    (int)std::is_same_v<std::indirect_result_t<Fn, const int*>, long>,
    (int)std::is_same_v<std::indirect_result_t<Fn, std::move_iterator<int*>>, int>,
    (int)std::is_same_v<std::indirect_result_t<const Fn, int*, int*>, short>,
    (int)std::is_same_v<std::indirect_result_t<Fn, float*>, int&>,
    (int)std::is_same_v<std::indirect_result_t<Fn, int**>, void>,
    (int)has_irt<std::identity, const int*>,
    (int)has_irt<NoInv, int*>);
  static_assert(std::is_same_v<std::indirect_result_t<Fn, const int*>, long>);
  static_assert(std::is_same_v<std::indirect_result_t<Fn, std::move_iterator<int*>>, int>);
  return 0;
}
''')

cases['14-projected'] = ('projected', r'''
// projected<I,Proj>: value_type = remove_cvref_t<indirect_result_t<Proj&,I>>; difference_type if weakly_incrementable.
struct S { int k; };
struct Neg { int operator()(int x) const { return -x; } };
struct Incomplete;
template<class T> struct Holder { T t; };
using P = Holder<Incomplete>*;
template<class I,class Proj> using projection = std::projected<I,Proj>;
int main(){
  using P0 = projection<int*, std::identity>;
  using P1 = projection<int*, Neg>;
  using P2 = projection<S*, decltype(&S::k)>;
  std::printf("p0_vt=%d p0_ref=%d p0_dt=%d p1_vt=%d p1_ref=%d p1_dt=%d p2_vt=%d p2_ref=%d p2_dt=%d\n",
    (int)std::is_same_v<typename P0::value_type,int>,
    (int)std::is_same_v<std::iter_reference_t<P0>, int&>,
    (int)requires { typename P0::difference_type; },
    (int)std::is_same_v<typename P1::value_type,int>,
    (int)std::is_same_v<std::iter_reference_t<P1>, int>,
    (int)requires { typename P1::difference_type; },
    (int)std::is_same_v<typename P2::value_type,int>,
    (int)std::is_same_v<std::iter_reference_t<P2>, int&>,
    (int)requires { typename P2::difference_type; });
  static_assert(std::indirectly_readable<P0>);
  static_assert(std::indirectly_readable<P1>);
  static_assert(std::indirectly_readable<P2>);
  static_assert(std::equality_comparable<Holder<Incomplete>*>);
  return 0;
}
''')

cases['15-default_sentinel_t'] = ('default_sentinel_t', r'''
// default_sentinel_t / default_sentinel: empty tag type denoting the end of a range whose
// iterator knows its bound (counted_iterator).
int main(){
  int a[5] = {1,2,3,4,5};
  std::counted_iterator<int*> ci(a, 3);
  static_assert(std::is_empty_v<std::default_sentinel_t>);
  static_assert(std::is_same_v<std::remove_cv_t<decltype(std::default_sentinel)>, std::default_sentinel_t>);
  static_assert(std::sentinel_for<std::default_sentinel_t, std::counted_iterator<int*>>);
  int sum = 0, n = 0;
  for (auto it = std::counted_iterator<int*>(a, 4); it != std::default_sentinel; ++it) { sum += *it; ++n; }
  std::printf("sum=%d n=%d eq0=%d dist=%ld\n", sum, n,
    (int)(ci == std::default_sentinel), (long)(std::default_sentinel - ci));
  return 0;
}
''')

cases['16-unreachable_sentinel_t'] = ('unreachable_sentinel_t', r'''
// unreachable_sentinel_t: upper bound of an unbounded interval; operator== is false for any weakly_incrementable.
constexpr std::size_t mystrlen(const char* s) {
  return std::ranges::find(s, std::unreachable_sentinel, '\0') - s;
}
constexpr std::size_t find_first(const char* haystack, const char* needle) {
  const char* needle_end = needle + mystrlen(needle);
  auto found = std::ranges::search(haystack, std::unreachable_sentinel, needle, needle_end);
  return found.begin() - haystack;
}
int main(){
  int a[3] = {1,2,3};
  int* p = a;
  std::printf("eq=%d eq2=%d len=%ld first=%ld\n",
    (int)(std::unreachable_sentinel == p), (int)(p == std::unreachable_sentinel),
    (long)mystrlen("The quick brown fox"), (long)find_first("unsigned short int", "short"));
  static_assert(std::unreachable_sentinel == p == false);
  static_assert(mystrlen("abc") == 3);
  static_assert(find_first("unsigned short int", "short") == 9);
  return 0;
}
''')

cases['17-move_sentinel'] = ('move_sentinel', r'''
// move_sentinel<S>: sentinel adaptor for std::move_iterator; operator== / operator- forward to base.
int main(){
  int a[4] = {1,2,3,4};
  std::move_sentinel<int*> ms(a + 4);
  std::move_sentinel<int*> md;
  std::move_iterator<int*> mi(a);
  std::move_iterator<int*> me(a + 4);
  static_assert(std::sentinel_for<std::move_sentinel<int*>, std::move_iterator<int*>>);
  static_assert(std::sized_sentinel_for<std::move_sentinel<int*>, std::move_iterator<int*>>);
  static_assert(std::semiregular<std::move_sentinel<int*>>);
  int n = 0;
  for (auto it = mi; it != ms; ++it) ++n;
  std::printf("n=%d eq=%d dist=%ld base_ok=%d cti=%d\n", n, (int)(mi == ms), (long)(ms - mi),
    (int)(ms.base() == a + 4), (int)(me != ms));
  return 0;
}
''')

cases['18-common_iterator'] = ('common_iterator', r'''
// common_iterator<I,S>: adapts a non-common range (distinct iterator/sentinel) into a common_range.
#include <cstdint>
struct Snt {
  int* end;
  friend bool operator==(int* p, Snt s) { return p == s.end; }
  friend bool operator==(Snt s, int* p) { return p == s.end; }
  friend long operator-(Snt s, int* p) { return s.end - p; }
  friend long operator-(int* p, Snt s) { return p - s.end; }
};
int main(){
  int a[5] = {1,2,3,4,5};
  using CI = std::common_iterator<int*, Snt>;
  static_assert(std::input_or_output_iterator<CI>);
  static_assert(std::forward_iterator<CI>);
  static_assert(std::sentinel_for<CI, CI>);
  CI b = CI(a); CI e = CI(Snt{a + 5});
  CI first = b;
  int sum = 0, n = 0;
  CI start = b;
  for (; !(start == e); ++start) { sum += *start; ++n; }
  std::printf("sum=%d n=%d ge=%ld base_ok=%d eq=%d\n", sum, n, (long)(e - b),
    (int)(*first == 1), (int)(b != e));
  return 0;
}
''')

cases['19-counted_iterator'] = ('counted_iterator', r'''
// counted_iterator<I>: iterator adaptor knowing the distance to the end; == default_sentinel iff count()==0.
int main(){
  int a[6] = {10,20,30,40,50,60};
  std::counted_iterator<int*> ci(a, 4);
  static_assert(std::input_iterator<decltype(ci)>);
  static_assert(std::forward_iterator<decltype(ci)>);
  static_assert(std::random_access_iterator<decltype(ci)>);
  std::printf("count=%ld dir=%d ci_eq_sent=%d dist=%ld idx=%d base_ok=%d\n",
    (long)ci.count(), (int)(*ci), (int)(ci == std::default_sentinel),
    (long)(std::default_sentinel - ci), (int)ci[2], (int)(ci.base() == a));
  int sum = 0, n = 0;
  for (auto it = std::counted_iterator<int*>(a, 5); it != std::default_sentinel; ++it) { sum += *it; ++n; }
  std::counted_iterator<int*> x(a, 2), y(a + 2, 0);
  std::printf("sum=%d n=%d cmp=%d\n", sum, n, (int)(x > y));
  return 0;
}
''')

cases['20-ranges-iter_move'] = ('ranges::iter_move', r'''
// ranges::iter_move: CPO yielding an rvalue reference (or prvalue) from an iterator.
#include <memory>
struct ProxIt {
  using value_type = int; using difference_type = std::ptrdiff_t;
  int* p = nullptr;
  int operator*() const { return *p; }
  friend int&& iter_move(const ProxIt& i) noexcept { return static_cast<int&&>(*i.p); }
  ProxIt& operator++() { ++p; return *this; }
  ProxIt operator++(int) { auto t = *this; ++p; return t; }
};
struct NoDeref {
  struct Tag {};
  friend int&& iter_move(const NoDeref&) noexcept { static int x; return static_cast<int&&>(x); }
  friend Tag& operator*(NoDeref&);   // * returns Tag& (non-int) — iter_move still via ADL
};
struct MoveOnly {
  int v;
  MoveOnly(int x) : v(x) {}
  MoveOnly(const MoveOnly&) = delete; MoveOnly& operator=(const MoveOnly&) = delete;
  MoveOnly(MoveOnly&&) = default; MoveOnly& operator=(MoveOnly&&) = default;
};
template<class T> constexpr bool can_imove = requires(T t) { std::ranges::iter_move(t); };
int main(){
  int a[3] = {1,2,3};
  int* p = a;
  static_assert(std::is_same_v<decltype(std::ranges::iter_move(p)), int&&>);
  static_assert(std::is_same_v<decltype(std::ranges::iter_move(std::move_iterator<int*>(p))), int&&>);
  ProxIt px{a};
  static_assert(std::is_same_v<decltype(std::ranges::iter_move(px)), int&&>);
  MoveOnly mv[2] = {MoveOnly(1), MoveOnly(2)};
  MoveOnly* mp = mv;
  MoveOnly taken = std::ranges::iter_move(mp);
  int&& r = std::ranges::iter_move(ProxIt{a});
  std::printf("p=%d mv=%d prox=%d adl_no_deref=%d no_deref=%d\n",
    (int)std::is_same_v<decltype(std::ranges::iter_move(p)), int&&>,
    (int)std::is_same_v<decltype(std::ranges::iter_move(mp)), MoveOnly&&>,
    (int)std::is_same_v<decltype(std::ranges::iter_move(px)), int&&>,
    (int)can_imove<NoDeref>, (int)can_imove<int>);
  (void)r; (void)taken;
  std::printf("moved=%d\n", taken.v);
  return 0;
}
''')

here = os.path.dirname(os.path.abspath(__file__))
for slug in sorted(cases):
    name, body = cases[slug]
    d = os.path.join(here, slug)
    os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, 'case.cpp'), 'w') as f:
        f.write(COMMON.strip() + '\n' + body.strip() + '\n')
print('wrote', len(cases), 'cases')
