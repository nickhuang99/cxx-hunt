STD = "c++20"
FEATURES = [
 dict(slug="01-iterator-common-iterator-operator-star", feature="std::common_iterator::operator*", paper="P0896R4 (C++20)", page="iterator/common iterator/operator*",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]{1,2,3};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI it{std::counted_iterator<int*>{a, 1}}; *it = 7; std::iter_reference_t<CI> r = *it;
  std::printf("r=%d a0=%d\n", r, a[0]); }'''),
 dict(slug="02-iterator-common-iterator-operator-minus", feature="std::common_iterator operator-", paper="P0896R4 (C++20)", page="iterator/common iterator/operator-",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]{0,1,2,3,4};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI b{std::counted_iterator{a, 5}}, m{std::counted_iterator{a+3, 2}}, e{std::default_sentinel};
  std::printf("d1=%ld d2=%ld\n", (long)(m - b), (long)(e - b)); }'''),
 dict(slug="03-iterator-common-iterator-operator-assign", feature="std::common_iterator::operator=", paper="P0896R4 (C++20)", page="iterator/common iterator/operator=",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]{1,2,3};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI x{std::counted_iterator{a,3}}; CI y{std::default_sentinel}; y = x;
  std::printf("eq=%d v=%d\n", y==x, *y); }'''),
 dict(slug="04-iterator-counted-iterator-base", feature="std::counted_iterator::base", paper="P0896R4 (C++20)", page="iterator/counted iterator/base",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3}; std::counted_iterator<int*> it{a+1, 2};
  std::printf("baseoff=%ld val=%d\n", (long)(it.base()-a), *it.base()); }'''),
 dict(slug="05-iterator-counted-iterator-count", feature="std::counted_iterator::count", paper="P0896R4 (C++20)", page="iterator/counted iterator/count",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3}; std::counted_iterator<int*> it{a,3};
  std::printf("c0=%ld", (long)it.count()); ++it; std::printf(" c1=%ld", (long)it.count()); ++it;
  std::printf(" c2=%ld\n", (long)it.count()); }'''),
 dict(slug="06-iterator-counted-iterator-counted-iterator", feature="std::counted_iterator::counted_iterator (constructor)", paper="P0896R4 (C++20)", page="iterator/counted iterator/counted iterator",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3};
  std::counted_iterator<int*> d; std::counted_iterator<int*> it{a+1, 2};
  std::counted_iterator<const int*> cit{it};
  std::printf("d=%ld it=%ld v=%d cit=%ld cv=%d\n", (long)d.count(), (long)it.count(), *it, (long)cit.count(), *cit); }'''),
 dict(slug="07-iterator-counted-iterator-iter-move", feature="std::ranges::iter_move(std::counted_iterator)", paper="P0896R4 (C++20)", page="iterator/counted iterator/iter move",
      code=r'''#include <iterator>
#include <string>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::string> v{"xy","zz"}; std::counted_iterator<std::vector<std::string>::iterator> it{v.begin(), 2};
  std::string s = std::ranges::iter_move(it);
  std::printf("moved=[%s] src=[%s] cnt=%ld\n", s.c_str(), v[0].c_str(), (long)it.count()); }'''),
 dict(slug="08-iterator-counted-iterator-iter-swap", feature="std::ranges::iter_swap(std::counted_iterator)", paper="P0896R4 (C++20)", page="iterator/counted iterator/iter swap",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; using CI = std::counted_iterator<std::vector<int>::iterator>;
  CI a{v.begin(), 3}, b{v.begin()+2, 1}; std::ranges::iter_swap(a, b);
  std::printf("v=%d,%d,%d\n", v[0], v[1], v[2]); }'''),
 dict(slug="09-iterator-counted-iterator-iterator-traits", feature="std::iterator_traits<std::counted_iterator>", paper="P0896R4 (C++20)", page="iterator/counted iterator/iterator traits",
      code=r'''#include <iterator>
#include <type_traits>
#include <cstdio>
int main(){ using CI = std::counted_iterator<int*>;
  std::printf("value=%d diff=%d ptr=%d\n",
    (int)std::is_same_v<std::iterator_traits<CI>::value_type, int>,
    (int)std::is_same_v<std::iterator_traits<CI>::difference_type, std::ptrdiff_t>,
    (int)std::is_same_v<std::iterator_traits<CI>::pointer, int*>); }'''),
 dict(slug="10-iterator-counted-iterator-iterator-traits-dup", feature="std::iterator_traits<std::counted_iterator> (category / random_access_iterator)", paper="P0896R4 (C++20)", page="iterator/counted iterator/iterator traits",
      note="duplicate page within batch (same as 09) — aspect: iterator_category + random_access_iterator concept",
      code=r'''#include <iterator>
#include <type_traits>
#include <vector>
#include <cstdio>
int main(){ using CI = std::counted_iterator<std::vector<int>::iterator>;
  std::printf("cat=%d ra=%d rai=%d\n",
    (int)std::is_same_v<std::iterator_traits<CI>::iterator_category, std::random_access_iterator_tag>,
    (int)std::random_access_iterator<CI>,
    (int)std::random_access_iterator<std::counted_iterator<int*>>); }'''),
 dict(slug="11-iterator-counted-iterator-operator-arith", feature="std::counted_iterator operator++/--/+=/-=", paper="P0896R4 (C++20)", page="iterator/counted iterator/operator arith",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3,4,5}; std::counted_iterator<int*> it{a,5};
  ++it; auto old = it++; --it; it += 2; it -= 1;
  std::printf("v=%d c=%ld old=%d\n", *it, (long)it.count(), *old); }'''),
 dict(slug="12-iterator-counted-iterator-operator-at", feature="std::counted_iterator::operator[]", paper="P0896R4 (C++20)", page="iterator/counted iterator/operator at",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={10,20,30,40}; std::counted_iterator<int*> it{a,4};
  std::printf("at0=%d at2=%d at3=%d\n", it[0], it[2], it[3]); }'''),
 dict(slug="13-iterator-counted-iterator-operator-cmp", feature="std::counted_iterator operator cmp", paper="P0896R4 (C++20)", page="iterator/counted iterator/operator cmp",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3,4}; using CI = std::counted_iterator<int*>;
  CI x{a,4}, y{a,4}, z{a+1,4};
  std::printf("eq=%d ne=%d lt=%d gt=%d\n", x==y, x!=z, x<z, z>x); }'''),
 dict(slug="14-iterator-counted-iterator-operator-cmp2", feature="std::counted_iterator operator cmp2 (sentinel, iteration)", paper="P0896R4 (C++20)", page="iterator/counted iterator/operator cmp2",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3}; std::counted_iterator<int*> it{a,2}; int sum=0;
  for(; it != std::default_sentinel; ++it) sum += *it;
  std::printf("sum=%d end=%d\n", sum, it==std::default_sentinel); }'''),
 dict(slug="15-iterator-counted-iterator-operator-cmp2-dup", feature="std::counted_iterator operator cmp2 (default_sentinel equality)", paper="P0896R4 (C++20)", page="iterator/counted iterator/operator cmp2",
      note="duplicate page within batch (same as 14) — aspect: direct == / != against default_sentinel",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3}; using CI = std::counted_iterator<int*>;
  CI it1{a,3}, it0{a,0};
  std::printf("ne=%d eq=%d rev=%d\n", it1!=std::default_sentinel, it0==std::default_sentinel, std::default_sentinel==it0); }'''),
 dict(slug="16-iterator-counted-iterator-operator-star", feature="std::counted_iterator::operator*", paper="P0896R4 (C++20)", page="iterator/counted iterator/operator*",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={5,6,7}; std::counted_iterator<int*> it{a+2, 1};
  *it = 9; const std::counted_iterator<int*> cit{a+1, 2};
  std::printf("v=%d const=%d c=%ld\n", a[2], *cit, (long)cit.count()); }'''),
 dict(slug="17-iterator-counted-iterator-operator-plus", feature="std::counted_iterator operator+ (n + it)", paper="P0896R4 (C++20)", page="iterator/counted iterator/operator+",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={10,20,30,40}; std::counted_iterator<int*> it{a,4};
  auto j = 2 + it; auto k = it + 3;
  std::printf("j=%d jc=%ld k=%d kc=%ld\n", *j, (long)j.count(), *k, (long)k.count()); }'''),
 dict(slug="18-iterator-counted-iterator-operator-minus", feature="std::counted_iterator operator- (it - n)", paper="P0896R4 (C++20)", page="iterator/counted iterator/operator-",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={10,20,30,40}; std::counted_iterator<int*> it{a+3,1};
  auto j = it - 2;
  std::printf("j=%d jc=%ld\n", *j, (long)j.count()); }'''),
 dict(slug="19-iterator-counted-iterator-operator-minus-2", feature="std::counted_iterator operator- (default_sentinel)", paper="P0896R4 (C++20)", page="iterator/counted iterator/operator-2",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3,4}; std::counted_iterator<int*> it{a,3};
  auto d1 = it - std::default_sentinel; auto d2 = std::default_sentinel - it;
  std::printf("d1=%ld d2=%ld\n", (long)d1, (long)d2); }'''),
 dict(slug="20-iterator-counted-iterator-operator-minus-2-dup", feature="std::counted_iterator operator-2 (default_sentinel, constexpr path)", paper="P0896R4 (C++20)", page="iterator/counted iterator/operator-2",
      note="duplicate page within batch (same as 19) — aspect: non-constexpr sized_array form (constexpr path kept in lib-027)",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3,4,5,6}; std::counted_iterator<int*> it{a,4};
  auto d1 = it - std::default_sentinel; auto d2 = std::default_sentinel - it;
  std::printf("d1=%ld d2=%ld eq=%d\n", (long)d1, (long)d2, d1 + d2 == 0); }'''),
]
