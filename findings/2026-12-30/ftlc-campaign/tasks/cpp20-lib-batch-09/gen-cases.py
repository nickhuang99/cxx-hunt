# generator: writes case.cpp for the 20 iterator features (run from this dir)
import os, textwrap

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
#include <iterator>
'''

cases = {}

cases['01-indirectly_readable'] = ('indirectly_readable', r'''
// indirectly_readable: int*, vector iterator, const_iterator; negative: non-dereferenceable
struct NotDeref { using value_type = int; };
struct ReadProxy {
  using value_type = int;
  using difference_type = std::ptrdiff_t;
  int operator*() const;
};
template<class I> constexpr bool IR = std::indirectly_readable<I>;
int main(){
  std::printf("ptr=%d viter=%d cviter=%d lister=%d str=%d notderef=%d proxy=%d\n",
    (int)IR<int*>, (int)IR<std::vector<int>::iterator>, (int)IR<std::vector<int>::const_iterator>,
    (int)IR<std::list<int>::iterator>, (int)IR<std::string::const_iterator>,
    (int)IR<NotDeref>, (int)IR<ReadProxy>);
  static_assert(std::indirectly_readable<int*>);
  static_assert(!std::indirectly_readable<NotDeref>);
  return 0;
}
''')

cases['02-indirectly_writable'] = ('indirectly_writable', r'''
// indirectly_writable<Out,T>: int* writable with int, not with const char*; back_insert_iterator writable with int
struct OutProxy {
  void operator=(int) {}
};
struct WI {
  using value_type = int;
  using difference_type = std::ptrdiff_t;
  int* p = nullptr;
  int& operator*() const { return *p; }
  WI& operator++() { ++p; return *this; }
  WI operator++(int) { auto t = *this; ++p; return t; }
};
int main(){
  std::printf("ptr_int=%d ptr_cchar=%d ptr_void=%d backins=%d ostream_it=%d\n",
    (int)std::indirectly_writable<int*, int>,
    (int)std::indirectly_writable<int*, const char*>,
    (int)std::indirectly_writable<int*, void>,
    (int)std::indirectly_writable<std::back_insert_iterator<std::vector<int>>, int>,
    (int)std::indirectly_writable<std::ostream_iterator<int>, int>);
  static_assert(std::indirectly_writable<int*, int>);
  static_assert(!std::indirectly_writable<int*, const char*>);
  return 0;
}
''')

cases['03-weakly_incrementable'] = ('weakly_incrementable', r'''
// weakly_incrementable: int* yes; InIter yes; no-increment type no; unsigned difference_type no
struct Inc {
  using difference_type = std::ptrdiff_t;
  Inc& operator++(); Inc operator++(int);
  bool operator==(const Inc&) const = default;
};
struct BadDiff {
  using difference_type = unsigned;
  BadDiff& operator++(); BadDiff operator++(int);
};
struct NoInc { using difference_type = std::ptrdiff_t; };
int main(){
  std::printf("ptr=%d inc=%d baddiff=%d noinc=%d bool=%d\n",
    (int)std::weakly_incrementable<int*>, (int)std::weakly_incrementable<Inc>,
    (int)std::weakly_incrementable<BadDiff>, (int)std::weakly_incrementable<NoInc>,
    (int)std::weakly_incrementable<bool>);
  static_assert(std::weakly_incrementable<int*>);
  static_assert(!std::weakly_incrementable<NoInc>);
  return 0;
}
''')

cases['04-incrementable'] = ('incrementable', r'''
// incrementable = regular + weakly_incrementable; needs equality_comparable
struct NoEq {
  using difference_type = std::ptrdiff_t;
  NoEq& operator++(); NoEq operator++(int);
};
struct WithEq {
  using difference_type = std::ptrdiff_t;
  WithEq& operator++(); WithEq operator++(int);
  bool operator==(const WithEq&) const = default;
};
int main(){
  std::printf("ptr=%d witheq=%d noeq=%d viter=%d\n",
    (int)std::incrementable<int*>, (int)std::incrementable<WithEq>,
    (int)std::incrementable<NoEq>, (int)std::incrementable<std::vector<int>::iterator>);
  static_assert(std::incrementable<int*>);
  static_assert(!std::incrementable<NoEq>);
  return 0;
}
''')

cases['05-is-integer-like'] = ('is-integer-like / is-signed-integer-like', r'''
// __is_integer_like (exposition-only) observable via weakly_incrementable / difference_type
template<class T> void show(const char* n){
  std::printf("%s wi=%d ", n, (int)std::weakly_incrementable<T>);
}
int main(){
  struct P { using difference_type = std::ptrdiff_t; P& operator++(); P operator++(int); };
  (void)show<P>; (void)show<int>;
  std::printf("int=%d bool=%d char=%d long=%d pdiff=%d double=%d\n",
    (int)std::weakly_incrementable<int*>, (int)std::weakly_incrementable<bool*>,
    (int)std::weakly_incrementable<char*>, (int)std::weakly_incrementable<long*>,
    (int)std::weakly_incrementable<std::ptrdiff_t*>, (int)std::weakly_incrementable<double*>);
  static_assert(std::weakly_incrementable<int*>);   // int is integer-like
  static_assert(!std::weakly_incrementable<bool*>); // bool is NOT integer-like (__integral_nonbool)
  static_assert(!std::weakly_incrementable<double*>);
  return 0;
}
''')

cases['06-sentinel_for'] = ('sentinel_for', r'''
// sentinel_for<S,I>: semiregular S + weakly-equality-comparable with I
struct Snt {
  int* end = nullptr;
  friend bool operator==(int* p, Snt s){ return p == s.end; }
  friend bool operator==(Snt s, int* p){ return p == s.end; }
};
struct BadSnt {  // non-comparable
  friend bool operator==(const BadSnt&, const BadSnt&) = default;
};
int main(){
  std::printf("ptr_ptr=%d ptr_long=%d ptr_snt=%d ptr_badsnt=%d viter_snt=%d\n",
    (int)std::sentinel_for<int*, int*>, (int)std::sentinel_for<long, int*>,
    (int)std::sentinel_for<Snt, int*>, (int)std::sentinel_for<BadSnt, int*>,
    (int)std::sentinel_for<Snt, std::vector<int>::iterator>);
  static_assert(std::sentinel_for<int*, int*>);
  static_assert(!std::sentinel_for<long, int*>);
  return 0;
}
''')

cases['07-sized_sentinel_for'] = ('sized_sentinel_for', r'''
// sized_sentinel_for = sentinel_for + operator- returns a type satisfying sized_sentinel_for's difference_type (+ swappable)
struct SntNoSub {
  int* end = nullptr;
  friend bool operator==(int* p, SntNoSub s){ return p == s.end; }
  friend bool operator==(SntNoSub s, int* p){ return p == s.end; }
};
struct SntSub {
  int* end = nullptr;
  friend bool operator==(int* p, SntSub s){ return p == s.end; }
  friend bool operator==(SntSub s, int* p){ return p == s.end; }
  friend std::ptrdiff_t operator-(int* p, SntSub s){ return p - s.end; }
  friend std::ptrdiff_t operator-(SntSub s, int* p){ return s.end - p; }
};
int main(){
  int a[4] = {1,2,3,4};
  std::printf("ptr_ptr=%d ptr_sntnosub=%d ptr_sntsub=%d long_ptr=%d dist=%td\n",
    (int)std::sized_sentinel_for<int*, int*>, (int)std::sized_sentinel_for<SntNoSub, int*>,
    (int)std::sized_sentinel_for<SntSub, int*>, (int)std::sized_sentinel_for<long, int*>,
    (int*)0 ? 0 : (std::ptrdiff_t)((a+4) - SntSub{a+4}));
  static_assert(std::sized_sentinel_for<int*, int*>);
  static_assert(!std::sized_sentinel_for<SntNoSub, int*>);
  return 0;
}
''')

cases['08-input_iterator'] = ('input_iterator', r'''
// input_iterator: int* and InIter yes; output-only tag no; int** no (int** is forward though) -> use istream_iterator
#include <sstream>
struct InIter {
  using iterator_concept = std::input_iterator_tag;
  using value_type = int;
  using difference_type = std::ptrdiff_t;
  int* p = nullptr;
  int operator*() const { return *p; }
  InIter& operator++() { ++p; return *this; }
  InIter operator++(int) { auto t = *this; ++p; return t; }
  bool operator==(const InIter&) const = default;
};
struct OutOnly {
  using iterator_concept = std::output_iterator_tag;
  using value_type = void;
  using difference_type = std::ptrdiff_t;
  int* p = nullptr;
  int& operator*() const { return *p; }
  OutOnly& operator++() { ++p; return *this; }
  OutOnly operator++(int) { auto t = *this; ++p; return t; }
  bool operator==(const OutOnly&) const = default;
};
int main(){
  std::istringstream ss("1 2");
  std::istream_iterator<int> is(ss), eos;
  std::printf("ptr=%d viter=%d initer=%d outonly=%d istream_it=%d backins=%d\n",
    (int)std::input_iterator<int*>, (int)std::input_iterator<std::vector<int>::iterator>,
    (int)std::input_iterator<InIter>, (int)std::input_iterator<OutOnly>,
    (int)std::input_iterator<std::istream_iterator<int>>,
    (int)std::input_iterator<std::back_insert_iterator<std::vector<int>>>);
  static_assert(std::input_iterator<int*>);
  static_assert(!std::input_iterator<OutOnly>);
  return 0;
}
''')

cases['09-output_iterator'] = ('output_iterator', r'''
// output_iterator<Out,T>: input_or_output_iterator + indirectly_writable
#include <sstream>
int main(){
  std::printf("ptr_int=%d ptr_cchar=%d backins_int=%d backins_char=%d viter_int=%d ostream_it_int=%d\n",
    (int)std::output_iterator<int*, int>, (int)std::output_iterator<int*, const char*>,
    (int)std::output_iterator<std::back_insert_iterator<std::vector<int>>, int>,
    (int)std::output_iterator<std::back_insert_iterator<std::vector<int>>, const char*>,
    (int)std::output_iterator<std::vector<int>::iterator, int>,
    (int)std::output_iterator<std::ostream_iterator<int>, int>);
  static_assert(std::output_iterator<std::back_insert_iterator<std::vector<int>>, int>);
  static_assert(!std::output_iterator<int*, const char*>);
  return 0;
}
''')

cases['10-input_or_output_iterator'] = ('input_or_output_iterator', r'''
// input_or_output_iterator: weakly_incrementable + *i referenceable; bare struct fails
struct Bare { using difference_type = std::ptrdiff_t; };
struct OnlyDeref {
  using difference_type = std::ptrdiff_t;
  int& operator*() const;
};
struct IncNoDeref {
  using difference_type = std::ptrdiff_t;
  IncNoDeref& operator++(); IncNoDeref operator++(int);
  IncNoDeref& operator*() const;
};
struct It {
  using difference_type = std::ptrdiff_t;
  int* p = nullptr;
  int& operator*() const { return *p; }
  It& operator++() { ++p; return *this; }
  It operator++(int) { auto t = *this; ++p; return t; }
};
int main(){
  std::printf("ptr=%d bare=%d onlyderef=%d incnoderef=%d it=%d viter=%d backins=%d\n",
    (int)std::input_or_output_iterator<int*>, (int)std::input_or_output_iterator<Bare>,
    (int)std::input_or_output_iterator<OnlyDeref>, (int)std::input_or_output_iterator<IncNoDeref>,
    (int)std::input_or_output_iterator<It>,
    (int)std::input_or_output_iterator<std::vector<int>::iterator>,
    (int)std::input_or_output_iterator<std::back_insert_iterator<std::vector<int>>>);
  static_assert(std::input_or_output_iterator<int*>);
  static_assert(!std::input_or_output_iterator<OnlyDeref>);
  return 0;
}
''')

cases['11-forward_iterator'] = ('forward_iterator', r'''
// forward_iterator: int*, vector/list/forward_list iterator yes; istream_iterator & back_insert_iterator no
#include <sstream>
int main(){
  std::istringstream ss("1 2");
  std::printf("ptr=%d viter=%d lister=%d flister=%d istream_it=%d backins=%d\n",
    (int)std::forward_iterator<int*>, (int)std::forward_iterator<std::vector<int>::iterator>,
    (int)std::forward_iterator<std::list<int>::iterator>,
    (int)std::forward_iterator<std::forward_list<int>::iterator>,
    (int)std::forward_iterator<std::istream_iterator<int>>,
    (int)std::forward_iterator<std::back_insert_iterator<std::vector<int>>>);
  static_assert(std::forward_iterator<int*>);
  static_assert(!std::forward_iterator<std::istream_iterator<int>>);
  return 0;
}
''')

cases['12-bidirectional_iterator'] = ('bidirectional_iterator', r'''
// bidirectional_iterator: list yes; forward_list no; vector/int* yes
int main(){
  std::printf("ptr=%d viter=%d lister=%d flister=%d\n",
    (int)std::bidirectional_iterator<int*>, (int)std::bidirectional_iterator<std::vector<int>::iterator>,
    (int)std::bidirectional_iterator<std::list<int>::iterator>,
    (int)std::bidirectional_iterator<std::forward_list<int>::iterator>);
  static_assert(std::bidirectional_iterator<std::list<int>::iterator>);
  static_assert(!std::bidirectional_iterator<std::forward_list<int>::iterator>);
  return 0;
}
''')

cases['13-random_access_iterator'] = ('random_access_iterator', r'''
// random_access_iterator: vector yes; list/forward_list no; runtime use of ordered comparison
int main(){
  std::vector<int> v = {10,20,30};
  auto it = v.begin();
  bool lt = (it < it + 2), ge = (it + 2 >= it);
  std::printf("ptr=%d viter=%d lister=%d flister=%d lt=%d ge=%d v=%d d=%td\n",
    (int)std::random_access_iterator<int*>, (int)std::random_access_iterator<std::vector<int>::iterator>,
    (int)std::random_access_iterator<std::list<int>::iterator>,
    (int)std::random_access_iterator<std::forward_list<int>::iterator>,
    (int)lt, (int)ge, *(it + 2), (it + 2) - it);
  static_assert(std::random_access_iterator<std::vector<int>::iterator>);
  static_assert(!std::random_access_iterator<std::list<int>::iterator>);
  return 0;
}
''')

cases['14-contiguous_iterator'] = ('contiguous_iterator', r'''
// contiguous_iterator: int*, vector<int>::iterator yes; list/forward_list no; to_address data pointer
int main(){
  std::vector<int> v = {7,8,9};
  auto it = v.begin();
  std::printf("ptr=%d viter=%d cviter=%d lister=%d flister=%d sameptr=%d d=%td\n",
    (int)std::contiguous_iterator<int*>, (int)std::contiguous_iterator<std::vector<int>::iterator>,
    (int)std::contiguous_iterator<std::vector<int>::const_iterator>,
    (int)std::contiguous_iterator<std::list<int>::iterator>,
    (int)std::contiguous_iterator<std::forward_list<int>::iterator>,
    (int)(std::to_address(it) == v.data()), std::to_address(it + 2) - std::to_address(it));
  static_assert(std::contiguous_iterator<int*>);
  static_assert(!std::contiguous_iterator<std::list<int>::iterator>);
  return 0;
}
''')

cases['15-iterator-tags'] = ('iterator tags', r'''
// iterator_category tag hierarchy incl new C++20 contiguous_iterator_tag
#include <type_traits>
int main(){
  using namespace std;
  std::printf("c_ra=%d c_bid=%d c_fwd=%d c_in=%d c_out=%d | ra_bid=%d bid_fwd=%d fwd_in=%d | out_in=%d | same=%d\n",
    (int)std::is_base_of_v<random_access_iterator_tag, contiguous_iterator_tag>,
    (int)std::is_base_of_v<bidirectional_iterator_tag, contiguous_iterator_tag>,
    (int)std::is_base_of_v<forward_iterator_tag, contiguous_iterator_tag>,
    (int)std::is_base_of_v<input_iterator_tag, contiguous_iterator_tag>,
    (int)std::is_base_of_v<output_iterator_tag, contiguous_iterator_tag>,
    (int)std::is_base_of_v<bidirectional_iterator_tag, random_access_iterator_tag>,
    (int)std::is_base_of_v<forward_iterator_tag, bidirectional_iterator_tag>,
    (int)std::is_base_of_v<input_iterator_tag, forward_iterator_tag>,
    (int)std::is_base_of_v<input_iterator_tag, output_iterator_tag>,
    (int)std::is_same_v<std::iterator_traits<int*>::iterator_category, random_access_iterator_tag>);
  static_assert(std::is_base_of_v<random_access_iterator_tag, contiguous_iterator_tag>);
  static_assert(!std::is_base_of_v<input_iterator_tag, output_iterator_tag>);
  return 0;
}
''')

cases['16-iter-t-aliases'] = ('iter_value_t / iter_difference_t / iter_reference_t / ...', r'''
// iter_* aliases for int*, vector<int>::iterator, const int*
#include <type_traits>
int main(){
  std::printf("val=%d diff=%d ref=%d rref=%d cref=%d cval=%d\n",
    (int)std::is_same_v<std::iter_value_t<int*>, int>,
    (int)std::is_same_v<std::iter_difference_t<int*>, std::ptrdiff_t>,
    (int)std::is_same_v<std::iter_reference_t<int*>, int&>,
    (int)std::is_same_v<std::iter_rvalue_reference_t<int*>, int&&>,
    (int)std::is_same_v<std::iter_common_reference_t<int*>, int&>,
    (int)std::is_same_v<std::iter_value_t<const int* const>, int>);
  static_assert(std::is_same_v<std::iter_value_t<int*>, int>);
  return 0;
}
''')

cases['17-incrementable-traits'] = ('incrementable_traits', r'''
// incrementable_traits: pointers -> ptrdiff_t, ::difference_type, operator-, const T, empty
#include <type_traits>
#include <cstddef>
struct WithDiff { using difference_type = int; };
struct WithSub { friend long operator-(const WithSub&, const WithSub&); };
struct WithSubNonIntegral { friend double operator-(const WithSubNonIntegral&, const WithSubNonIntegral&); };
struct Empty {};
int has_diff = 0;
int main(){
  std::printf("ptr=%d cptr=%d withdiff=%d withsub=%d nonsub=%d empty=%d\n",
    (int)std::is_same_v<std::incrementable_traits<int*>::difference_type, std::ptrdiff_t>,
    (int)std::is_same_v<std::incrementable_traits<const int*>::difference_type, std::ptrdiff_t>,
    (int)std::is_same_v<std::incrementable_traits<WithDiff>::difference_type, int>,
    (int)std::is_same_v<std::incrementable_traits<WithSub>::difference_type, long>,
    (int)std::is_same_v<std::incrementable_traits<WithSubNonIntegral>::difference_type, double>,
    (int)std::is_same_v<std::incrementable_traits<Empty>::difference_type, void>);
  static_assert(std::is_same_v<std::incrementable_traits<int*>::difference_type, std::ptrdiff_t>);
  static_assert(std::is_same_v<std::incrementable_traits<WithDiff>::difference_type, int>);
  return 0;
}
''')

cases['18-indirectly-readable-traits'] = ('indirectly_readable_traits', r'''
// indirectly_readable_traits: ptr, const ptr, array, value_type member, element_type member, conflict -> empty
#include <type_traits>
struct WithValue { using value_type = int; };
struct WithElem { using element_type = long; };
struct WithBoth { using value_type = int; using element_type = long; };
int main(){
  std::printf("ptr=%d cptr=%d arr=%d arr_const=%d withval=%d withelem=%d both=%d\n",
    (int)std::is_same_v<std::indirectly_readable_traits<int*>::value_type, int>,
    (int)std::is_same_v<std::indirectly_readable_traits<int* const>::value_type, int>,
    (int)std::is_same_v<std::indirectly_readable_traits<int[3]>::value_type, int>,
    (int)std::is_same_v<std::indirectly_readable_traits<const int[3]>::value_type, int>,
    (int)std::is_same_v<std::indirectly_readable_traits<WithValue>::value_type, int>,
    (int)std::is_same_v<std::indirectly_readable_traits<WithElem>::value_type, long>,
    (int)std::is_same_v<std::indirectly_readable_traits<WithBoth>::value_type, void>);
  static_assert(std::is_same_v<std::indirectly_readable_traits<int*>::value_type, int>);
  return 0;
}
''')

cases['19-indirectly-unary-invocable'] = ('indirectly_unary_invocable / indirectly_regular_unary_invocable', r'''
// indirectly_unary_invocable: F invocable on value and reference with common_reference_with result
int square(int x) { return x * x; }
struct ValRefDiff {
  int operator()(int) const { return 1; }
  long operator()(const int&) const { return 2; }
};
struct NonInv { };
int main(){
  auto lam = [](int x){ return x + 1; };
  std::printf("fn=%d lam=%d valrefdiff=%d noninv=%d reg_lam=%d reg_valrefdiff=%d\n",
    (int)std::indirectly_unary_invocable<decltype(&square), std::vector<int>::iterator>,
    (int)std::indirectly_unary_invocable<decltype(lam), int*>,
    (int)std::indirectly_unary_invocable<ValRefDiff, int*>,
    (int)std::indirectly_unary_invocable<NonInv, int*>,
    (int)std::indirectly_regular_unary_invocable<decltype(lam), int*>,
    (int)std::indirectly_regular_unary_invocable<ValRefDiff, int*>);
  static_assert(std::indirectly_unary_invocable<decltype(&square), int*>);
  static_assert(!std::indirectly_unary_invocable<NonInv, int*>);
  int x = 5; auto r = std::indirectly_unary_invocable<decltype(lam), int*> ? lam(x) : 0;
  std::printf("res=%d\n", r);
  return 0;
}
''')

cases['20-indirect-unary-predicate'] = ('indirect_unary_predicate', r'''
// indirect_unary_predicate: bool-returning predicate on value & ref; int-returning functor NOT boolean-testable
struct IsEven { bool operator()(int x) const { return x % 2 == 0; } };
struct ReturnsInt { int operator()(int x) const { return x; } };
struct NonCopyable {
  NonCopyable() = default; NonCopyable(const NonCopyable&) = delete;
  bool operator()(int x) const { return x > 0; }
};
int main(){
  std::vector<int> v = {2, 4}; std::vector<int> o = {1, 3};
  std::printf("even_v=%d even_ptr=%d retint=%d noncopy=%d predicateless=%d\n",
    (int)std::indirect_unary_predicate<IsEven, std::vector<int>::iterator>,
    (int)std::indirect_unary_predicate<IsEven, int*>,
    (int)std::indirect_unary_predicate<ReturnsInt, int*>,
    (int)std::indirect_unary_predicate<NonCopyable, int*>,
    (int)std::indirect_unary_predicate<std::less<int>, int*>);
  static_assert(std::indirect_unary_predicate<IsEven, int*>);
  static_assert(!std::indirect_unary_predicate<ReturnsInt, int*>);
  std::printf("r=%d\n", (int)IsEven{}(*v.begin()));
  return 0;
}
''')

for d,(title, body) in cases.items():
    os.makedirs(d, exist_ok=True)
    with open(os.path.join(d,'case.cpp'),'w') as f:
        f.write(COMMON + body)
print(len(cases),"written")
