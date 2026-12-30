STD = "c++20"
FEATURES = [
 dict(slug="01-iterator-counted-iterator-iter-swap", feature="std::ranges::iter_swap(std::counted_iterator)", paper="P0896R4", page="iterator/counted iterator/iter swap",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; using CI = std::counted_iterator<std::vector<int>::iterator>;
  CI a{v.begin(), 3}, b{v.begin()+2, 1}; std::ranges::iter_swap(a, b);
  std::printf("v=%d,%d,%d\n", v[0], v[1], v[2]); }'''),
 dict(slug="02-iterator-counted-iterator-iterator-traits", feature="std::iterator_traits<std::counted_iterator>", paper="P0896R4", page="iterator/counted iterator/iterator traits",
      code=r'''#include <iterator>
#include <type_traits>
#include <cstdio>
int main(){ using CI = std::counted_iterator<int*>;
  std::printf("value=%d diff=%d ptr=%d\n",
    (int)std::is_same_v<std::iterator_traits<CI>::value_type, int>,
    (int)std::is_same_v<std::iterator_traits<CI>::difference_type, std::ptrdiff_t>,
    (int)std::is_same_v<std::iterator_traits<CI>::pointer, int*>); }'''),
 dict(slug="03-iterator-counted-iterator-counted-iterator", feature="std::counted_iterator::counted_iterator (constructor)", paper="P0896R4", page="iterator/counted iterator/counted iterator",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3};
  std::counted_iterator<int*> d; std::counted_iterator<int*> it{a+1, 2};
  std::counted_iterator<const int*> cit{it};
  std::printf("d=%ld it=%ld v=%d cit=%ld cv=%d\n", (long)d.count(), (long)it.count(), *it, (long)cit.count(), *cit); }'''),
 dict(slug="04-iterator-counted-iterator-operator-assign", feature="std::counted_iterator::operator=", paper="P0896R4", page="iterator/counted iterator/operator=",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3,4}; std::counted_iterator<int*> it{a,4};
  it = std::counted_iterator<int*>{a+2, 2};
  std::printf("v=%d c=%ld\n", *it, (long)it.count()); }'''),
 dict(slug="05-iterator-counted-iterator-base", feature="std::counted_iterator::base", paper="P0896R4", page="iterator/counted iterator/base",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3}; std::counted_iterator<int*> it{a+1, 2};
  std::printf("baseoff=%ld val=%d\n", (long)(it.base()-a), *it.base()); }'''),
 dict(slug="06-iterator-counted-iterator-count", feature="std::counted_iterator::count", paper="P0896R4", page="iterator/counted iterator/count",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3}; std::counted_iterator<int*> it{a,3};
  std::printf("c0=%ld", (long)it.count()); ++it; std::printf(" c1=%ld", (long)it.count()); ++it;
  std::printf(" c2=%ld\n", (long)it.count()); }'''),
 dict(slug="07-iterator-counted-iterator-operator-star", feature="std::counted_iterator::operator*", paper="P0896R4", page="iterator/counted iterator/operator*",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={5,6,7}; std::counted_iterator<int*> it{a+2, 1};
  *it = 9; const std::counted_iterator<int*> cit{a+1, 2};
  std::printf("v=%d const=%d c=%ld\n", a[2], *cit, (long)cit.count()); }'''),
 dict(slug="08-iterator-counted-iterator-operator-at", feature="std::counted_iterator::operator[]", paper="P0896R4", page="iterator/counted iterator/operator at",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={10,20,30,40}; std::counted_iterator<int*> it{a,4};
  std::printf("at0=%d at2=%d at3=%d\n", it[0], it[2], it[3]); }'''),
 dict(slug="09-iterator-counted-iterator-operator-arith", feature="std::counted_iterator operator++/--/+=/-=", paper="P0896R4", page="iterator/counted iterator/operator arith",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3,4,5}; std::counted_iterator<int*> it{a,5};
  ++it; auto old = it++; --it; it += 2; it -= 1;
  std::printf("v=%d c=%ld old=%d\n", *it, (long)it.count(), *old); }'''),
 dict(slug="10-iterator-counted-iterator-operator-cmp2", feature="std::counted_iterator operator cmp2 (sentinel, iteration)", paper="P0896R4", page="iterator/counted iterator/operator cmp2",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3}; std::counted_iterator<int*> it{a,2}; int sum=0;
  for(; it != std::default_sentinel; ++it) sum += *it;
  std::printf("sum=%d end=%d\n", sum, it==std::default_sentinel); }'''),
 dict(slug="11-iterator-counted-iterator-operator-minus-2", feature="std::counted_iterator operator-2 (default_sentinel, large count)", paper="P0896R4", page="iterator/counted iterator/operator-2",
      code=r'''#include <cstdio>
#include <initializer_list>
#include <iterator>
int main(){ static constexpr auto v = {1,2,3,4,5,6};
  constexpr std::counted_iterator<std::initializer_list<int>::const_iterator> it{v.begin(), 4};
  constexpr auto d1 = it - std::default_sentinel; constexpr auto d2 = std::default_sentinel - it;
  static_assert(d1 == -4 && d2 == 4);
  std::printf("d1=%ld d2=%ld\n", (long)d1, (long)d2); }'''),
 dict(slug="12-iterator-counted-iterator-iterator-traits", feature="std::iterator_traits<std::counted_iterator> (category / random_access_iterator)", paper="P0896R4", page="iterator/counted iterator/iterator traits",
      code=r'''#include <iterator>
#include <type_traits>
#include <vector>
#include <cstdio>
int main(){ using CI = std::counted_iterator<std::vector<int>::iterator>;
  std::printf("cat=%d ra=%d rai=%d\n",
    (int)std::is_same_v<std::iterator_traits<CI>::iterator_category, std::random_access_iterator_tag>,
    (int)std::random_access_iterator<CI>,
    (int)std::random_access_iterator<std::counted_iterator<int*>>); }'''),
 dict(slug="13-iterator-common-iterator-operator-cmp", feature="std::common_iterator operator==", paper="P0896R4", page="iterator/common iterator/operator cmp",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]{0,1,2,3};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI i1{std::counted_iterator{a + 0, 2}}, i2{std::counted_iterator{a + 1, 2}}, i3{std::counted_iterator{a + 0, 3}};
  CI e{std::default_sentinel};
  std::printf("ne=%d eq=%d eqe=%d\n", i1!=i2, i1==i3, e==CI{std::counted_iterator{a+0,0}}); }'''),
 dict(slug="14-iterator-common-iterator-operator-minus", feature="std::common_iterator operator-", paper="P0896R4", page="iterator/common iterator/operator-",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]{0,1,2,3,4};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI b{std::counted_iterator{a, 5}}, m{std::counted_iterator{a+3, 2}}, e{std::default_sentinel};
  std::printf("d1=%ld d2=%ld\n", (long)(m - b), (long)(e - b)); }'''),
 dict(slug="15-iterator-common-iterator-iter-move", feature="std::ranges::iter_move(std::common_iterator)", paper="P0896R4", page="iterator/common iterator/iter move",
      code=r'''#include <iterator>
#include <string>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::string> v{"ab","cd"};
  using CI = std::common_iterator<std::counted_iterator<std::vector<std::string>::iterator>, std::default_sentinel_t>;
  CI it{std::counted_iterator{v.begin(), 2}};
  std::string s = std::ranges::iter_move(it);
  std::printf("moved=[%s]\n", s.c_str()); }'''),
 dict(slug="16-iterator-common-iterator-iter-swap", feature="std::ranges::iter_swap(std::common_iterator)", paper="P0896R4", page="iterator/common iterator/iter swap",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]{1,2,3};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI x{std::counted_iterator<int*>{a, 3}}, y{std::counted_iterator<int*>{a+2, 1}};
  std::ranges::iter_swap(x, y);
  std::printf("a=%d,%d,%d\n", a[0], a[1], a[2]); }'''),
 dict(slug="17-iterator-common-iterator-incrementable-traits", feature="std::incrementable_traits<std::common_iterator>", paper="P0896R4", page="iterator/common iterator/incrementable traits",
      code=r'''#include <iterator>
#include <type_traits>
#include <cstdio>
int main(){ using CI = std::common_iterator<std::counted_iterator<long*>, std::default_sentinel_t>;
  std::printf("diff=%d size=%d\n", (int)std::is_same_v<std::incrementable_traits<CI>::difference_type, std::ptrdiff_t>,
    (int)std::is_same_v<std::incrementable_traits<CI>::difference_type, long>); }'''),
 dict(slug="18-iterator-common-iterator-iterator-traits", feature="std::iterator_traits<std::common_iterator>", paper="P0896R4", page="iterator/common iterator/iterator traits",
      code=r'''#include <iterator>
#include <type_traits>
#include <cstdio>
int main(){ using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  std::printf("value=%d diff=%d cat=%d\n",
    (int)std::is_same_v<std::iterator_traits<CI>::value_type, int>,
    (int)std::is_same_v<std::iterator_traits<CI>::difference_type, std::ptrdiff_t>,
    (int)std::is_same_v<std::iterator_traits<CI>::iterator_category, std::forward_iterator_tag>); }'''),
 dict(slug="19-iterator-common-iterator-common-iterator", feature="std::common_iterator::common_iterator (constructor)", paper="P0896R4", page="iterator/common iterator/common iterator",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]{1,2,3};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI i1{std::counted_iterator{a,3}}; CI i2{std::default_sentinel}; CI i3{i1};
  std::printf("v=%d eqsent=%d cp=%d\n", *i1, i2==CI{std::counted_iterator{a,0}}, *i3); }'''),
 dict(slug="20-iterator-common-iterator-operator-assign", feature="std::common_iterator::operator=", paper="P0896R4", page="iterator/common iterator/operator=",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]{1,2,3};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI i{std::counted_iterator{a,3}}; i = std::counted_iterator{a+1, 2};
  std::printf("v=%d", *i); i = std::default_sentinel; std::printf(" end=%d\n", i==CI{std::default_sentinel}); }'''),
]
