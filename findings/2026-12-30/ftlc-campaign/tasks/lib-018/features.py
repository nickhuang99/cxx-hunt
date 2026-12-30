STD = "c++23"
# lib-018 (matrix/untested-100-batches.tsv line 19): 20 pages
# 01 ranges/join_with_view/iterator           02 ranges/join_with_view/sentinel/sentinel
# 03..09 ranges/enumerate_view/{iterator,sentinel} members
# 10..15 ranges/zip_view/{iterator,sentinel} members
# 16..19 ranges/zip_transform_view/{iterator,sentinel} members
# 20 types/is_unbounded_array
COMMON = r'''
#include <ranges>
#include <vector>
#include <list>
#include <string>
#include <cstdio>
#include <type_traits>
#include <concepts>
#include <iterator>
'''

FEATURES = [
 dict(slug="01-join-with-view-iterator", feature="std::ranges::join_with_view<V,Pattern>::iterator",
      paper="P2441R2", page="ranges/join_with_view/iterator",
      note="ftlc cc=1: join_with_view::iterator has no converting ctor iterator<!Const> -> iterator<Const> (ranges::const_iterator_t<join_with_view> init fails); gcc=clang cc=0 run identical -> NEW candidate (issue-draft)",
      code=COMMON + r'''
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
'''),

 dict(slug="02-join-with-view-sentinel-sentinel", feature="std::ranges::join_with_view<V,Pattern>::sentinel<Const>::sentinel",
      paper="P2441R2", page="ranges/join_with_view/sentinel/sentinel",
      note="ftlc cc=1: join_with_view::sentinel has no converting ctor sentinel<!Const> -> sentinel<Const> (ranges::const_sentinel_t<join_with_view> = end() fails); gcc=clang cc=0; same root cause as 01 (issue-draft in 01)",
      code=COMMON + r'''
int main() {
  std::vector<std::string> v{"ab", "cd"};
  auto jw = v | std::views::join_with('-');
  auto cjw = v | std::views::join_with('-');
  using S  = std::ranges::sentinel_t<decltype(jw)>;
  using CS = std::ranges::sentinel_t<decltype(cjw)>;
  std::printf("S_dflt=%d CS_dflt=%d same_type=%d\n",
              (int)std::default_initializable<S>, (int)std::default_initializable<CS>,
              (int)std::same_as<S, CS>);
  S s{};
  CS cs = s;
  std::printf("begin_eq_constsent=%d\n", (int)(jw.begin() == cs));
  auto se = jw.end();
  int n = 0;
  for (auto i = jw.begin(); i != se; ++i) ++n;
  std::printf("scan=%d at_end=%d\n", n, (int)(jw.begin() == se));
  // const V join_with -> const sentinel, still a common range for a common outer
  const auto& cv = v;
  auto rj = cv | std::views::join_with('-');
  int cn = 0;
  for (auto i = rj.begin(); i != rj.end(); ++i) ++cn;
  std::printf("const_scan=%d\n", cn);
  // sentinel<!Const> -> sentinel<Const>  [range.join.with.sentinel] ctor (2)
  std::ranges::const_sentinel_t<decltype(jw)> cs2 = jw.end();
  std::printf("cs2_eq=%d\n", (int)(jw.begin() == cs2));
}
'''),

 dict(slug="03-enumerate-view-iterator-operator-cmp", feature="enumerate_view::iterator::operator== / operator<=>",
      paper="P2164R9", page="ranges/enumerate_view/iterator/operator_cmp",
      note="ftlc: enumerate_view::iterator lacks the nested iterator_concept / iterator_category typedefs ([range.enumerate.iterator] Member types); gcc=clang=1 -> NEW candidate (issue-draft)",
      code=COMMON + r'''
int main() {
  std::vector<int> v{10, 20, 30, 40};
  auto e = std::views::enumerate(v);
  auto a = e.begin();
  auto b = a;
  ++b;
  std::printf("eq0=%d ne0=%d eq1=%d ne1=%d\n",
              (int)(a == a), (int)(a != a), (int)(a == b), (int)(a != b));
  std::printf("lt=%d le=%d gt=%d ge=%d cmp=%d cmp2=%d\n",
              (int)(a < b), (int)(a <= b), (int)(a > b), (int)(a >= b),
              (int)((a <=> b) < 0), (int)((b <=> a) > 0));
  auto c = b + 2;
  std::printf("adv_cmp=%d eq_self=%d\n", (int)(b < c), (int)(a == e.begin()));
  // member types [range.enumerate.iterator]: iterator_concept / iterator_category
  using I = std::ranges::iterator_t<decltype(e)>;
  std::printf("iterator_concept=%d iterator_category=%d\n",
              (int)requires { typename I::iterator_concept; },
              (int)requires { typename I::iterator_category; });
}
'''),

 dict(slug="04-enumerate-view-iterator-operator-arith2", feature="enumerate_view::iterator::operator+ / operator-",
      paper="P2164R9", page="ranges/enumerate_view/iterator/operator_arith2",
      note="it+n, n+it, it-n, it-it, +=/-= on a random access base; 3-way stdout identical",
      code=COMMON + r'''
int main() {
  std::vector<int> v{10, 20, 30, 40, 50};
  auto e = std::views::enumerate(v);
  auto it = e.begin();
  auto j = it + 2;
  std::printf("idx=%ld val=%d idx2=%ld val2=%d\n",
              (long)std::get<0>(*j), std::get<1>(*j), (long)std::get<0>(*(2 + it)), std::get<1>(*(2 + it)));
  std::printf("diff=%ld\n", (long)(j - it));
  auto k = j - 1;
  std::printf("minus=%ld/%d\n", (long)std::get<0>(*k), std::get<1>(*k));
  k += 2;
  std::printf("plus_assign=%ld\n", (long)std::get<0>(*k));
  k -= 3;
  std::printf("minus_assign=%ld\n", (long)std::get<0>(*k));
  std::printf("begin_plus_end=%ld end_begin=%ld\n",
              (long)((e.begin() + 5) - e.begin()), (long)(std::ranges::distance(e)));
}
'''),

 dict(slug="05-enumerate-view-iterator-iter-move", feature="enumerate_view::iterator::iter_move",
      paper="P2164R9", page="ranges/enumerate_view/iterator/iter_move",
      note="ranges::iter_move -> tuple<difference_type, range_rvalue_reference_t<Base>>, value moved out; 3-way stdout identical",
      code=COMMON + r'''
int main() {
  std::vector<std::string> v{"aa", "bb", "cc"};
  auto e = std::views::enumerate(v);
  auto m0 = std::ranges::iter_move(e.begin());
  std::printf("m0=%ld/%s left0=[%s] size0=%zu\n",
              (long)std::get<0>(m0), std::get<1>(m0).c_str(), v[0].c_str(), v[0].size());
  auto it = e.begin() + 1;
  auto m1 = std::ranges::iter_move(it);
  std::printf("m1=%ld/%s left1=[%s]\n", (long)std::get<0>(m1), std::get<1>(m1).c_str(), v[1].c_str());
  static_assert(std::is_same_v<decltype(m0), std::tuple<std::ptrdiff_t, std::string&&>>);
  std::printf("type=tuple<diff,string&&>\n");
}
'''),

 dict(slug="06-enumerate-view-sentinel-operator-cmp", feature="enumerate_view::sentinel::operator==",
      paper="P2164R9", page="ranges/enumerate_view/sentinel/operator_cmp",
      note="sentinel == iterator over a non-common base: values agree; ftlc models common_range=True vs gcc/clang False (known #1367 family, not reopened)",
      code=COMMON + r'''
#include <cstddef>
struct Fwd {
  struct It {
    int* p;
    using value_type = int; using difference_type = std::ptrdiff_t;
    int& operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
    It operator++(int) { It t = *this; ++p; return t; }
    bool operator==(const It& o) const { return p == o.p; }
  };
  struct Se { int* e; };
  friend bool operator==(const It& i, const Se& s) { return i.p == s.e; }
  int* b; int* e;
  It begin() const { return {b}; }
  Se end() const { return {e}; }
};
int main() {
  int xs[4]{10, 20, 30, 40};
  Fwd r{xs, xs + 4};
  auto e = std::views::enumerate(r);
  using S = std::ranges::sentinel_t<decltype(e)>;
  using I = std::ranges::iterator_t<decltype(e)>;
  static_assert(std::sentinel_for<S, I>);
  std::printf("distinct=%d common=%d ", (int)!std::same_as<S, I>, (int)std::ranges::common_range<decltype(e)>);
  auto it = e.begin();
  S se = e.end();
  std::printf("begin_eq=%d ne=%d eq_back=%d\n", (int)(it == se), (int)(it != se), (int)(se == it));
  while (!(it == se)) ++it;
  std::printf("at_end=%d\n", (int)(it == se));
}
'''),

 dict(slug="07-enumerate-view-sentinel-operator-minus", feature="enumerate_view::sentinel::operator-",
      paper="P2164R9", page="ranges/enumerate_view/sentinel/operator-",
      note="se-it / it-se distances on a sized non-common base; values agree; ftlc common_range=True vs gcc/clang False (known #1367 family, not reopened)",
      code=COMMON + r'''
#include <cstddef>
struct NCR {
  struct It {
    int* p;
    using value_type = int; using difference_type = std::ptrdiff_t;
    using iterator_concept = std::random_access_iterator_tag;
    using iterator_category = std::random_access_iterator_tag;
    int& operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
    It operator++(int) { It t = *this; ++p; return t; }
    It& operator--() { --p; return *this; }
    It operator--(int) { It t = *this; --p; return t; }
    It& operator+=(std::ptrdiff_t n) { p += n; return *this; }
    It& operator-=(std::ptrdiff_t n) { p -= n; return *this; }
    It operator+(std::ptrdiff_t n) const { return {p + n}; }
    It operator-(std::ptrdiff_t n) const { return {p - n}; }
    std::ptrdiff_t operator-(const It& o) const { return p - o.p; }
    int& operator[](std::ptrdiff_t n) const { return p[n]; }
    bool operator==(const It&) const = default;
    auto operator<=>(const It&) const = default;
  };
  struct Se { int* e; };
  friend bool operator==(const It& i, const Se& s) { return i.p == s.e; }
  friend std::ptrdiff_t operator-(const Se& s, const It& i) { return s.e - i.p; }
  friend std::ptrdiff_t operator-(const It& i, const Se& s) { return i.p - s.e; }
  int* b; int* e;
  It begin() const { return {b}; }
  Se end() const { return {e}; }
  std::ptrdiff_t size() const { return e - b; }
};
int main() {
  int xs[5]{10, 20, 30, 40, 50};
  NCR r{xs, xs + 5};
  auto e = std::views::enumerate(r);
  using S = std::ranges::sentinel_t<decltype(e)>;
  using I = std::ranges::iterator_t<decltype(e)>;
  static_assert(std::sentinel_for<S, I>);
  auto it = e.begin();
  S se = e.end();
  std::printf("distinct=%d common=%d ", (int)!std::same_as<S, I>, (int)std::ranges::common_range<decltype(e)>);
  std::printf("se-it=%ld it-se=%ld\n", (long)(se - it), (long)(it - se));
  ++it; ++it;
  std::printf("at2 d=%ld idx=%ld\n", (long)(se - it), (long)it.index());
  std::printf("dist=%ld\n", (long)std::ranges::distance(e));
}
'''),

 dict(slug="08-enumerate-view-iterator-operator-star", feature="enumerate_view::iterator::operator*",
      paper="P2164R9", page="ranges/enumerate_view/iterator/operator_star_",
      note="*it -> tuple<difference_type, range_reference_t<Base>> (index, element reference); 3-way stdout identical",
      code=COMMON + r'''
int main() {
  std::vector<std::string> v{"aa", "bb", "cc"};
  auto e = std::views::enumerate(v);
  auto it = e.begin();
  auto [i0, s0] = *it;
  std::printf("%ld:%s ", (long)i0, s0.c_str());
  std::get<1>(*it) = "zz";
  std::printf("wrote=%s ", v[0].c_str());
  ++it;
  auto r = *it;
  std::printf("%ld:%s\n", (long)std::get<0>(r), std::get<1>(r).c_str());
  static_assert(std::is_same_v<decltype(*it), std::tuple<std::ptrdiff_t, std::string&>>);
  // const iterate: const-qualified base value
  const auto& cv = v;
  auto cew = std::views::enumerate(cv);
  auto [k, x] = *cew.begin();
  std::printf("const=%ld:%s\n", (long)k, x.c_str());
}
'''),

 dict(slug="09-enumerate-view-iterator-operator-at", feature="enumerate_view::iterator::operator[]",
      paper="P2164R9", page="ranges/enumerate_view/iterator/operator_at",
      note="it[n] == *(it+n) for a random access base, incl. negative displacement from a later iterator; 3-way stdout identical",
      code=COMMON + r'''
int main() {
  std::vector<int> v{10, 20, 30, 40, 50};
  auto e = std::views::enumerate(v);
  auto it = e.begin();
  auto r = it[2];
  std::printf("at2=%ld/%d ", (long)std::get<0>(r), std::get<1>(r));
  auto it3 = it + 3;
  auto r2 = it3[-2];
  std::printf("neg=%ld/%d ", (long)std::get<0>(r2), std::get<1>(r2));
  auto r3 = it[4];
  std::printf("at4=%ld/%d\n", (long)std::get<0>(r3), std::get<1>(r3));
  std::get<1>(it[1]) = 99;
  std::printf("write=%d\n", v[1]);
  static_assert(std::is_same_v<decltype(it[2]), std::tuple<std::ptrdiff_t, int&>>);
}
'''),

 dict(slug="10-zip-view-iterator-operator-cmp", feature="zip_view::iterator::operator== / operator< / <=>",
      paper="P2321R2", page="ranges/zip_view/iterator/operator_cmp",
      note="zip(vec,vec) and zip(vec,list): ==/!=/</<=/>/>=/<=>, strong_ordering; 3-way stdout identical",
      code=COMMON + r'''
int main() {
  std::vector<int> a{1, 2, 3, 4}, b{10, 20, 30};
  std::list<char> l{'w', 'x', 'y'};
  auto z = std::views::zip(a, b);
  auto i = z.begin();
  auto j = i;
  ++j;
  std::printf("eq=%d ne=%d lt=%d le=%d gt=%d ge=%d cmp=%d\n",
              (int)(i == j), (int)(i != j), (int)(i < j), (int)(i <= j), (int)(i > j), (int)(i >= j),
              (int)((i <=> j) < 0));
  std::printf("self=%d strong=%d\n", (int)(i == i),
              (int)std::is_same_v<decltype(i <=> j), std::strong_ordering>);
  auto zl = std::views::zip(a, l);
  auto li = zl.begin();
  auto lj = li;
  ++lj;
  std::printf("list ez=%d lj=%d\n", (int)(li == lj), (int)(li != lj));
  std::printf("list_end=%d %d\n", (int)(li == zl.end()), (int)(zl.end() == lj));
}
'''),

 dict(slug="11-zip-view-iterator-operator-arith2", feature="zip_view::iterator::operator+ / operator-",
      paper="P2321R2", page="ranges/zip_view/iterator/operator_arith2",
      note="it+n, n+it, it-n, it-it, +=/-=, it[n]; 3-way stdout identical",
      code=COMMON + r'''
int main() {
  std::vector<int> a{1, 2, 3, 4, 5}, b{10, 20, 30, 40, 50};
  auto z = std::views::zip(a, b);
  auto it = z.begin();
  auto j = it + 2;
  std::printf("plus=%d,%d\n", std::get<0>(*j), std::get<1>(*j));
  std::printf("nplus=%d,%d\n", std::get<0>(*(3 + it)), std::get<1>(*(3 + it)));
  std::printf("diff=%ld\n", (long)(j - it));
  auto k = j - 1;
  std::printf("minus=%d,%d\n", std::get<0>(*k), std::get<1>(*k));
  k += 2;
  std::printf("plus_assign=%d,%d\n", std::get<0>(*k), std::get<1>(*k));
  k -= 3;
  std::printf("minus_assign=%d,%d\n", std::get<0>(*k), std::get<1>(*k));
  std::printf("at=%d,%d\n", std::get<0>(it[4]), std::get<1>(it[4]));
  std::printf("end-begin=%ld\n", (long)(z.end() - z.begin()));
}
'''),

 dict(slug="12-zip-view-iterator-iter-move", feature="zip_view::iterator::iter_move",
      paper="P2321R2", page="ranges/zip_view/iterator/iter_move",
      note="ranges::iter_move -> tuple<iter_rvalue_reference_t<...>> and moves the payload; 3-way stdout identical",
      code=COMMON + r'''
int main() {
  std::vector<std::string> a{"aa", "bb"};
  std::vector<int> b{1, 2};
  auto z = std::views::zip(a, b);
  auto m = std::ranges::iter_move(z.begin());
  std::printf("m=%s,%d left=[%s]\n", std::get<0>(m).c_str(), std::get<1>(m), a[0].c_str());
  static_assert(std::is_same_v<decltype(m), std::tuple<std::string&&, int&&>>);
  auto it = z.begin() + 1;
  auto m1 = std::ranges::iter_move(it);
  std::printf("m1=%s,%d left1=[%s]\n", std::get<0>(m1).c_str(), std::get<1>(m1), a[1].c_str());
}
'''),

 dict(slug="13-zip-view-iterator-iter-swap", feature="zip_view::iterator::iter_swap",
      paper="P2321R2", page="ranges/zip_view/iterator/iter_swap",
      note="ranges::iter_swap swaps every component of the tuple; 3-way stdout identical",
      code=COMMON + r'''
int main() {
  std::vector<int> a{1, 2, 3}, b{10, 20, 30};
  auto z = std::views::zip(a, b);
  std::ranges::iter_swap(z.begin(), z.begin() + 1);
  std::printf("a=%d,%d,%d b=%d,%d,%d\n", a[0], a[1], a[2], b[0], b[1], b[2]);
  auto i = z.begin() + 2;
  auto j = z.begin();
  std::ranges::iter_swap(i, j);
  std::printf("a2=%d,%d,%d b2=%d,%d,%d\n", a[0], a[1], a[2], b[0], b[1], b[2]);
  static_assert(std::indirectly_swappable<std::ranges::iterator_t<decltype(z)>>);
}
'''),

 dict(slug="14-zip-view-sentinel-operator-cmp", feature="zip_view::sentinel::operator==",
      paper="P2321R2", page="ranges/zip_view/sentinel/operator_cmp",
      note="iterator == sentinel for a non-common base multiset (vec,list); stops at the shortest range; 3-way stdout identical",
      code=COMMON + r'''
int main() {
  std::vector<int> a{1, 2, 3, 4};
  std::list<char> b{'w', 'x', 'y'};
  auto z = std::views::zip(a, b);
  using S = std::ranges::sentinel_t<decltype(z)>;
  using I = std::ranges::iterator_t<decltype(z)>;
  std::printf("distinct=%d\n", (int)!std::same_as<S, I>);
  auto it = z.begin();
  auto se = z.end();
  int n = 0;
  for (; it != se; ++it) ++n;
  std::printf("n=%d at_end=%d\n", n, (int)(it == se));
  auto i2 = z.begin();
  std::printf("begin_eq_end=%d begin_ne_end=%d\n", (int)(i2 == se), (int)(i2 != se));
  auto last = se;
  --it;
  std::printf("last_eq=%d\n", (int)(it == se));
  (void)last;
}
'''),

 dict(slug="15-zip-view-sentinel-operator-minus", feature="zip_view::sentinel::operator-",
      paper="P2321R2", page="ranges/zip_view/sentinel/operator-",
      note="sized non-common base (vec,BidiNC): it-se / se-it = minimal |distance|; 3-way stdout identical",
      code=COMMON + r'''
#include <cstddef>
struct BidiNC {
  struct It {
    int* p;
    using value_type = int; using difference_type = std::ptrdiff_t;
    using iterator_concept = std::bidirectional_iterator_tag;
    int& operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
    It operator++(int) { It t = *this; ++p; return t; }
    It& operator--() { --p; return *this; }
    It operator--(int) { It t = *this; --p; return t; }
    bool operator==(const It& o) const { return p == o.p; }
  };
  struct Se { int* e; };
  friend bool operator==(const It& i, const Se& s) { return i.p == s.e; }
  friend std::ptrdiff_t operator-(const Se& s, const It& i) { return s.e - i.p; }
  friend std::ptrdiff_t operator-(const It& i, const Se& s) { return i.p - s.e; }
  int* b; int* e;
  It begin() const { return {b}; }
  Se end() const { return {e}; }
  std::ptrdiff_t size() const { return e - b; }
};
int main() {
  std::vector<int> a{1, 2, 3, 4};
  int xs[3]{7, 8, 9};
  BidiNC nb{xs, xs + 3};
  auto z = std::views::zip(a, nb);
  using S = std::ranges::sentinel_t<decltype(z)>;
  using I = std::ranges::iterator_t<decltype(z)>;
  std::printf("bidi=%d sized=%d distinct=%d\n",
              (int)std::ranges::bidirectional_range<decltype(z)>,
              (int)std::ranges::sized_range<decltype(z)>, (int)!std::same_as<S, I>);
  auto it = z.begin();
  auto se = z.end();
  std::printf("it-se=%ld se-it=%ld\n", (long)(it - se), (long)(se - it));
  ++it;
  std::printf("after++ it-se=%ld se-it=%ld\n", (long)(it - se), (long)(se - it));
  std::printf("eq_end=%d\n", (int)(it == se));
}
'''),

 dict(slug="16-zip-transform-view-iterator-operator-cmp", feature="zip_transform_view::iterator::operator== / operator<=>",
      paper="P2321R2", page="ranges/zip_transform_view/iterator/operator_cmp",
      note="==/!=/</<=/>/>=/<=> on vector bases; 3-way stdout identical",
      code=COMMON + r'''
int main() {
  std::vector<int> a{1, 2, 3, 4}, b{10, 20, 30, 40};
  auto t = std::views::zip_transform([](int x, int y) { return x + y; }, a, b);
  auto i = t.begin();
  auto j = i;
  ++j;
  std::printf("eq=%d ne=%d lt=%d le=%d gt=%d ge=%d cmp=%d\n",
              (int)(i == j), (int)(i != j), (int)(i < j), (int)(i <= j), (int)(i > j), (int)(i >= j),
              (int)((i <=> j) < 0));
  std::printf("strong=%d self=%d\n", (int)std::is_same_v<decltype(i <=> j), std::strong_ordering>, (int)(i == i));
  auto t2 = std::views::zip_transform([](int x, int y) { return x + y; }, a, b);
  auto i2 = t2.begin() + 2;
  std::printf("p2=%d cmp_self=%d\n", *i2, (int)(i2 == (t2.begin() + 2)));
}
'''),

 dict(slug="17-zip-transform-view-iterator-operator-arith2", feature="zip_transform_view::iterator::operator+ / operator-",
      paper="P2321R2", page="ranges/zip_transform_view/iterator/operator_arith2",
      note="it+n, n+it, it-n, it-it, it[n], +=/-=; 3-way stdout identical",
      code=COMMON + r'''
int main() {
  std::vector<int> a{1, 2, 3, 4, 5}, b{10, 20, 30, 40, 50};
  auto t = std::views::zip_transform([](int x, int y) { return x * y; }, a, b);
  auto it = t.begin();
  auto j = it + 2;
  std::printf("plus=%d nplus=%d\n", *j, *(2 + it));
  std::printf("diff=%ld\n", (long)(j - it));
  auto k = j - 1;
  std::printf("minus=%d\n", *k);
  k += 3;
  std::printf("plus_assign=%d\n", *k);
  k -= 4;
  std::printf("minus_assign=%d\n", *k);
  std::printf("at=%d\n", it[3]);
  std::printf("end-begin=%ld\n", (long)(t.end() - t.begin()));
}
'''),

 dict(slug="18-zip-transform-view-sentinel-operator-cmp", feature="zip_transform_view::sentinel::operator==",
      paper="P2321R2", page="ranges/zip_transform_view/sentinel/operator_cmp",
      note="iterator == sentinel: over (vec,list), over (filter,filter), and over a non-common sized base; 3-way stdout identical",
      code=COMMON + r'''
#include <cstddef>
struct BidiNC {
  struct It {
    int* p;
    using value_type = int; using difference_type = std::ptrdiff_t;
    using iterator_concept = std::bidirectional_iterator_tag;
    int& operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
    It operator++(int) { It t = *this; ++p; return t; }
    It& operator--() { --p; return *this; }
    It operator--(int) { It t = *this; --p; return t; }
    bool operator==(const It& o) const { return p == o.p; }
  };
  struct Se { int* e; };
  friend bool operator==(const It& i, const Se& s) { return i.p == s.e; }
  friend std::ptrdiff_t operator-(const Se& s, const It& i) { return s.e - i.p; }
  friend std::ptrdiff_t operator-(const It& i, const Se& s) { return i.p - s.e; }
  int* b; int* e;
  It begin() const { return {b}; }
  Se end() const { return {e}; }
  std::ptrdiff_t size() const { return e - b; }
};
int main() {
  std::vector<int> a{1, 2, 3, 4};
  std::list<char> l{'w', 'x', 'y'};
  auto t = std::views::zip_transform([](int x, char c) { return x * 10 + (c - 'w'); }, a, l);
  using S = std::ranges::sentinel_t<decltype(t)>;
  using I = std::ranges::iterator_t<decltype(t)>;
  std::printf("distinct=%d\n", (int)!std::same_as<S, I>);
  auto it = t.begin();
  auto se = t.end();
  int n = 0;
  for (; it != se; ++it) ++n;
  std::printf("n=%d at_end=%d\n", n, (int)(it == se));
  std::printf("begin_eq_end=%d ne_end=%d\n", (int)(t.begin() == se), (int)(t.begin() != se));
  auto f1 = a | std::views::filter([](int x) { return x > 1; });
  auto f2 = a | std::views::filter([](int x) { return x < 4; });
  auto tf = std::views::zip_transform([](int x, int y) { return x + y; }, f1, f2);
  int fn = 0;
  for (auto i = tf.begin(); i != tf.end(); ++i) ++fn;
  std::printf("filter n=%d eq_end=%d\n", fn, (int)(tf.begin() == tf.end()));
  int xs[3]{7, 8, 9};
  BidiNC nb{xs, xs + 3};
  auto t2 = std::views::zip_transform([](int x, int y) { return x + y; }, a, nb);
  auto i2 = t2.begin();
  std::printf("nc eq_end=%d ne=%d\n", (int)(i2 == t2.end()), (int)(i2 != t2.end()));
  int cn = 0;
  for (auto i = t2.begin(); i != t2.end(); ++i) ++cn;
  std::printf("nc n=%d eq_end=%d\n", cn, (int)(i2 == t2.end()));
}
'''),

 dict(slug="19-zip-transform-view-sentinel-operator-minus", feature="zip_transform_view::sentinel::operator-",
      paper="P2321R2", page="ranges/zip_transform_view/sentinel/operator-",
      note="it-se / se-it on a sized non-common base (vec,BidiNC); 3-way stdout identical",
      code=COMMON + r'''
#include <cstddef>
struct BidiNC {
  struct It {
    int* p;
    using value_type = int; using difference_type = std::ptrdiff_t;
    using iterator_concept = std::bidirectional_iterator_tag;
    int& operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
    It operator++(int) { It t = *this; ++p; return t; }
    It& operator--() { --p; return *this; }
    It operator--(int) { It t = *this; --p; return t; }
    bool operator==(const It& o) const { return p == o.p; }
  };
  struct Se { int* e; };
  friend bool operator==(const It& i, const Se& s) { return i.p == s.e; }
  friend std::ptrdiff_t operator-(const Se& s, const It& i) { return s.e - i.p; }
  friend std::ptrdiff_t operator-(const It& i, const Se& s) { return i.p - s.e; }
  int* b; int* e;
  It begin() const { return {b}; }
  Se end() const { return {e}; }
  std::ptrdiff_t size() const { return e - b; }
};
int main() {
  std::vector<int> a{1, 2, 3, 4};
  int xs[3]{7, 8, 9};
  BidiNC nb{xs, xs + 3};
  auto t = std::views::zip_transform([](int x, int y) { return x + y; }, a, nb);
  using S = std::ranges::sentinel_t<decltype(t)>;
  using I = std::ranges::iterator_t<decltype(t)>;
  std::printf("distinct=%d sized=%d\n", (int)!std::same_as<S, I>, (int)std::ranges::sized_range<decltype(t)>);
  auto it = t.begin();
  auto se = t.end();
  std::printf("it-se=%ld se-it=%ld\n", (long)(it - se), (long)(se - it));
  ++it;
  std::printf("after++ it-se=%ld se-it=%ld\n", (long)(it - se), (long)(se - it));
  std::printf("byref=%ld\n", (long)(t.begin() - se));
}
'''),

 dict(slug="20-types-is-unbounded-array", feature="std::is_unbounded_array / std::is_unbounded_array_v",
      paper="P1357R1", page="types/is_unbounded_array",
      note="true only for T[] / cv T[] (incl. T[][N]); false for bounded, pointer, reference, void; FTM __cpp_lib_bounded_array_traits=201902L all 3",
      code=COMMON + r'''
static_assert(std::is_unbounded_array_v<int[]>);
static_assert(std::is_unbounded_array_v<const volatile int[]>);
static_assert(std::is_unbounded_array_v<int[][4]>);   // unknown bound outer
static_assert(!std::is_unbounded_array_v<int[3]>);
static_assert(!std::is_unbounded_array_v<int[3][4]>);
static_assert(!std::is_unbounded_array_v<int>);
static_assert(!std::is_unbounded_array_v<int*>);
static_assert(!std::is_unbounded_array_v<int(&)[]>);
static_assert(!std::is_unbounded_array_v<void>);
static_assert(!std::is_unbounded_array_v<std::is_unbounded_array<int[]>>);
static_assert(std::is_unbounded_array<int[]>::value);
static_assert(std::is_unbounded_array_v<double[]>);
int main() {
  std::printf("%d%d%d%d%d%d\n",
              (int)std::is_unbounded_array_v<int[]>, (int)std::is_unbounded_array_v<const int[]>,
              (int)std::is_unbounded_array_v<int[3]>, (int)std::is_unbounded_array_v<int*>,
              (int)std::is_unbounded_array_v<int(&)[]>, (int)std::is_unbounded_array_v<int[][2]>);
  typedef int open[];
  open a = {1, 2, 3};
  open& ra = a;
  std::printf("%d %d %d %d %zu\n",
              (int)std::is_unbounded_array_v<open>, (int)std::is_unbounded_array_v<decltype(a)>,
              (int)std::is_unbounded_array_v<decltype(ra)>, (int)std::is_unbounded_array_v<int[3][4]>, sizeof(a));
  // generic dispatch: unbounded array vs bounded array vs pointer via the trait
  auto kind = [](auto v) { return v ? 2 : 1; };
  std::printf("%d %d %d\n", kind(std::is_unbounded_array_v<int[]>),
              kind(std::is_unbounded_array_v<int[3]>), kind(std::is_unbounded_array_v<int*>));
}
'''),
]
