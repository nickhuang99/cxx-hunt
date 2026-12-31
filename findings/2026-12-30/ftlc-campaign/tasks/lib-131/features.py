STD = "c++20"
FEATURES = [
 dict(slug="01-iterator-counted-iterator-operator-assign", feature="std::counted_iterator::operator=", paper="P0896R4 (C++20)", page="iterator/counted iterator/operator=",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3,4}; std::counted_iterator<int*> it{a,4};
  it = std::counted_iterator<int*>{a+2, 2};
  std::printf("v=%d c=%ld\n", *it, (long)it.count()); }'''),
 dict(slug="02-iterator-default-sentinel", feature="std::default_sentinel / std::default_sentinel_t", paper="P0896R4 (C++20)", page="iterator/default sentinel",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3}; std::counted_iterator<int*> it{a,3};
  std::default_sentinel_t s = std::default_sentinel;
  std::printf("ne=%d eq=%d size=%zu\n", it != s, it == std::default_sentinel, sizeof(std::default_sentinel_t)); }'''),
 dict(slug="03-iterator-make-move-iterator", feature="std::make_move_iterator", paper="N4861", page="iterator/make move iterator",
      code=r'''#include <iterator>
#include <string>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::string> v{"abc","de"}; std::vector<std::string> out;
  auto mi = std::make_move_iterator(v.begin()); mi += 1;
  out.emplace_back(*mi);
  std::printf("out=[%s] src=[%s] empty=%d\n", out[0].c_str(), v[1].c_str(), (int)v[1].empty()); }'''),
 dict(slug="04-iterator-move-iterator-operator-arith", feature="std::move_iterator operator++/--/+=", paper="N4861", page="iterator/move iterator/operator arith",
      code=r'''#include <iterator>
#include <string>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::string> v{"aa","bb","cc","dd"};
  auto mi = std::make_move_iterator(v.begin()); mi++; auto old = mi++; mi--; mi += 1;
  std::printf("val=[%s] old=[%s]\n", std::string(*mi).c_str(), std::string(*old).c_str()); }'''),
 dict(slug="05-iterator-move-iterator-operator-minus", feature="std::move_iterator operator-", paper="N4861", page="iterator/move iterator/operator-",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto a = std::make_move_iterator(v.begin()); auto b = a + 3;
  std::printf("d=%ld n=%ld\n", (long)(b - a), (long)(a - b)); }'''),
 dict(slug="06-iterator-next", feature="std::next", paper="N4861", page="iterator/next",
      code=r'''#include <iterator>
#include <list>
#include <vector>
#include <cstdio>
int main(){ std::list<int> l{1,2,3,4}; auto it = l.begin();
  auto j = std::next(it, 2); auto k = std::next(it);
  std::printf("v=%d k=%d\n", *j, *k); std::vector<int> v{1,2,3}; std::printf("vn=%d\n", *std::next(v.begin(), 2)); }'''),
 dict(slug="07-iterator-reverse-iterator-iter-move", feature="std::ranges::iter_move(std::reverse_iterator)", paper="N4861", page="iterator/reverse iterator/iter move",
      code=r'''#include <iterator>
#include <string>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::string> v{"aa","bb","cc"};
  auto r = std::make_reverse_iterator(v.end());
  std::string s = std::ranges::iter_move(r);
  std::printf("moved=[%s] src=[%s]\n", s.c_str(), v.back().c_str()); }'''),
 dict(slug="08-iterator-reverse-iterator-iter-swap", feature="std::ranges::iter_swap(std::reverse_iterator)", paper="N4861", page="iterator/reverse iterator/iter swap",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3};
  std::ranges::iter_swap(std::make_reverse_iterator(v.end()), std::make_reverse_iterator(v.rend()));
  std::printf("v=%d,%d,%d\n", v[0], v[1], v[2]); }'''),
 dict(slug="09-iterator-reverse-iterator-operator-cmp", feature="std::reverse_iterator operator cmp", paper="N4861", page="iterator/reverse iterator/operator cmp",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4};
  std::reverse_iterator<std::vector<int>::iterator> r1(v.end()), r2(v.begin());
  std::printf("lt=%d ne=%d eq=%d le=%d\n", r1<r2, r1!=r2, r1==r1, r1<=r2); }'''),
 dict(slug="10-iterator-reverse-iterator-operator-minus", feature="std::reverse_iterator operator-", paper="N4861", page="iterator/reverse iterator/operator-",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4}; auto r = v.rbegin();
  auto r2 = r + 3;
  std::printf("diff=%ld bdiff=%ld val=%d\n", (long)(r2 - r), (long)(r - r2), *r2); }'''),
 dict(slug="11-named-req-legacy-iterator", feature="LegacyIterator named requirement", paper="N4861", page="named req",
      code=r'''#include <iterator>
#include <type_traits>
#include <vector>
#include <cstdio>
int main(){ using I = std::vector<int>::iterator;
  std::printf("it=%d traits=%d deref=%d\n", (int)std::is_same_v<std::iterator_traits<I>::value_type, int>,
    (int)std::is_same_v<std::iterator_traits<I>::difference_type, std::ptrdiff_t>, 1); }'''),
 dict(slug="12-named-req-legacy-input-iterator", feature="LegacyInputIterator named requirement", paper="N4861", page="named req",
      code=r'''#include <iterator>
#include <type_traits>
#include <sstream>
#include <cstdio>
int main(){ using I = std::istreambuf_iterator<char>;
  std::printf("cat=%d in=%d\n", (int)std::is_same_v<std::iterator_traits<I>::iterator_category, std::input_iterator_tag>,
    (int)std::is_same_v<std::iter_value_t<I>, char>); }'''),
 dict(slug="13-named-req-legacy-forward-iterator", feature="LegacyForwardIterator named requirement", paper="N4861", page="named req",
      code=r'''#include <iterator>
#include <type_traits>
#include <forward_list>
#include <cstdio>
int main(){ using I = std::forward_list<int>::iterator;
  std::printf("cat=%d fwd=%d\n", (int)std::is_same_v<std::iterator_traits<I>::iterator_category, std::forward_iterator_tag>,
    (int)std::is_same_v<std::iter_reference_t<I>, int&>); }'''),
 dict(slug="14-named-req-basic-formatter", feature="BasicFormatter named requirement", paper="P0645R10 (C++20)", page="named req/BasicFormatter",
      code=r'''#include <format>
#include <cstdio>
#include <string>
int main(){ std::string s = std::format("{:>5}", 42);
  std::printf("s=[%s] len=%zu\n", s.c_str(), s.size()); }'''),
 dict(slug="15-named-req-constexpr-iterator", feature="ConstexprIterator named requirement", paper="P0896R4 (C++20)", page="named req/ConstexprIterator",
      code=r'''#include <iterator>
#include <array>
#include <cstdio>
int main(){ constexpr int a[] = {1,2,3};
  constexpr auto it = std::counted_iterator<const int*>{a, 3};
  printf_x: ;
  std::printf("c=%ld v=%d\n", (long)it.count(), *it); }'''),
 dict(slug="16-named-req-contiguous-iterator", feature="ContiguousIterator named requirement", paper="P0896R4 (C++20)", page="named req/ContiguousIterator",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3};
  auto it = v.begin();
  std::printf("contig=%d off=%ld\n", (int)(&*it == v.data()), (long)(&*(it+2) - v.data())); }'''),
 dict(slug="17-named-req-formatter", feature="Formatter named requirement", paper="P0645R10 (C++20)", page="named req/Formatter",
      code=r'''#include <format>
#include <string>
#include <cstdio>
struct X{ int v; };
template<> struct std::formatter<X> : std::formatter<int> {
  auto format(X x, std::format_context& ctx) const { return std::formatter<int>::format(x.v, ctx); }
};
int main(){ std::printf("f=[%s]\n", std::format("x={}", X{7}).c_str()); }'''),
 dict(slug="18-named-req-range-adaptor-closure-object", feature="RangeAdaptorClosureObject named requirement", paper="P0896R4 (C++20)", page="named req/RangeAdaptorClosureObject",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4};
  auto c = std::views::filter([](int x){ return x % 2 == 0; });
  auto r = v | c;
  std::printf("n=%zu first=%d\n", (size_t)std::ranges::distance(r), *std::ranges::begin(r)); }'''),
 dict(slug="19-named-req-range-adaptor-object", feature="RangeAdaptorObject named requirement", paper="P0896R4 (C++20)", page="named req/RangeAdaptorObject",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{3,1,2};
  auto r = std::views::reverse(v);
  auto t = std::views::transform(v, [](int x){ return x * 2; });
  std::printf("rev=%d t0=%d\n", *std::ranges::begin(r), *std::ranges::begin(t)); }'''),
 dict(slug="20-numeric", feature="Numeric operations (numeric library page)", paper="N4861", page="numeric",
      code=r'''#include <numeric>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5};
  int s = std::accumulate(v.begin(), v.end(), 0);
  std::vector<int> o(v.size()); std::partial_sum(v.begin(), v.end(), o.begin());
  std::printf("sum=%d ps4=%d gcd=%d lcm=%d\n", s, o[4], std::gcd(12, 18), std::lcm(4, 6)); }'''),
]
