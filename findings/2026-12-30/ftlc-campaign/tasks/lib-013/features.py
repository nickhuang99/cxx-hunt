STD = "c++23"
FEATURES = [
 dict(slug="01-list-assign", feature="std::list::assign", paper="N/A", page="container/list/assign",
      code=r'''#include <list>
#include <cstdio>
int main(){ std::list<int> l{1,2}; l.assign(3, 5);
  int s = 0; for (int x : l) s += x; printf("%zu %d\n", l.size(), s); }'''),
 dict(slug="02-list-insert", feature="std::list::insert", paper="N/A", page="container/list/insert",
      code=r'''#include <list>
#include <cstdio>
int main(){ std::list<int> l{1,4}; l.insert(std::next(l.begin()), 2);
  printf("%zu %d\n", l.size(), *std::next(l.begin())); }'''),
 dict(slug="03-mdspan-extents-operator-eq", feature="std::extents::operator==", paper="P0009R18", page="container/mdspan/extents/operator==",
      code=r'''#include <mdspan>
#include <cstdio>
int main(){ std::extents<int,2,3> a{}; std::extents<int,2,3> b{};
  printf("%d\n", (int)(a == b)); }'''),
 dict(slug="04-mdspan-extents-deduction-guides", feature="std::extents deduction guides", paper="P0009R18", page="container/mdspan/extents/deduction_guides",
      code=r'''#include <mdspan>
#include <cstdio>
int main(){ std::extents e(2, 3);
  printf("%zu %d\n", e.rank(), (int)e.extent(1)); }'''),
 dict(slug="05-unordered-multiset-insert", feature="std::unordered_multiset::insert", paper="N/A", page="container/unordered_multiset/insert",
      code=r'''#include <unordered_set>
#include <cstdio>
int main(){ std::unordered_multiset<int> s; s.insert(1); s.insert(1);
  printf("%zu %zu\n", s.size(), s.count(1)); }'''),
 dict(slug="06-vector-assign", feature="std::vector::assign", paper="N/A", page="container/vector/assign",
      code=r'''#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; v.assign({7,8});
  printf("%zu %d %d\n", v.size(), v[0], v[1]); }'''),
 dict(slug="07-vector-insert", feature="std::vector::insert", paper="N/A", page="container/vector/insert",
      code=r'''#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,4}; v.insert(v.begin() + 1, {2, 3});
  printf("%zu %d %d %d\n", v.size(), v[1], v[2], v[3]); }'''),
 dict(slug="08-basic-const-iterator-operator-cmp2", feature="std::basic_const_iterator operator< / <=> (cmp2)", paper="P2278R4", page="iterator/basic_const_iterator/operator_cmp2",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3};
  auto a = std::make_const_iterator(v.begin()), b = a; ++b;
  printf("%d %d\n", (int)(a < b), (int)(b > a)); }'''),
 dict(slug="09-basic-const-iterator-operator-arith2", feature="std::basic_const_iterator operator+= / -= (arith2)", paper="P2278R4", page="iterator/basic_const_iterator/operator_arith2",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3};
  auto it = std::make_const_iterator(v.begin()); it += 2; it -= 1;
  printf("%d\n", *it); }'''),
 dict(slug="10-basic-const-iterator-operator-minus", feature="std::basic_const_iterator operator-", paper="P2278R4", page="iterator/basic_const_iterator/operator-",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3};
  auto a = std::make_const_iterator(v.begin()), b = std::make_const_iterator(v.end());
  printf("%td\n", b - a); }'''),
 dict(slug="11-basic-const-iterator-iter-move", feature="std::basic_const_iterator iter_move", paper="P2278R4", page="iterator/basic_const_iterator/iter_move",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{5};
  auto it = std::make_const_iterator(v.begin());
  printf("%d\n", std::ranges::iter_move(it)); }'''),
 dict(slug="12-basic-const-iterator-common-type", feature="std::basic_const_iterator common_type", paper="P2278R4", page="iterator/basic_const_iterator/common_type",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ using It = std::vector<int>::iterator;
  printf("%d\n", (int)std::is_same_v<std::common_type_t<std::basic_const_iterator<It>, It>, std::basic_const_iterator<It>>); }'''),
 dict(slug="13-basic-const-iterator-operator-cmp2-b", feature="std::basic_const_iterator operator<=> (cmp2)", paper="P2278R4", page="iterator/basic_const_iterator/operator_cmp2",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[2] = {1,2};
  auto x = std::make_const_iterator(a), y = std::make_const_iterator(a + 1);
  printf("%d\n", (int)((x <=> y) < 0)); }'''),
 dict(slug="14-basic-const-iterator-operator-arith2-b", feature="std::basic_const_iterator n + it", paper="P2278R4", page="iterator/basic_const_iterator/operator_arith2",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3};
  auto it = std::make_const_iterator(v.begin());
  printf("%d\n", *(1 + it)); }'''),
 dict(slug="15-basic-const-iterator-iter-move-b", feature="std::iter_move(std::basic_const_iterator)", paper="P2278R4", page="iterator/basic_const_iterator/iter_move",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{6};
  auto it = std::make_const_iterator(v.begin());
  int x = std::iter_move(it);
  printf("%d\n", x); }'''),
 dict(slug="16-basic-const-iterator-common-type-b", feature="std::basic_const_iterator common_type (iterator/sentinel)", paper="P2278R4", page="iterator/basic_const_iterator/common_type",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ using It = std::vector<int>::const_iterator;
  printf("%d\n", (int)std::is_same_v<std::basic_const_iterator<It>, std::basic_const_iterator<It>>); }'''),
 dict(slug="17-basic-const-iterator-ctor", feature="std::basic_const_iterator constructor", paper="P2278R4", page="iterator/basic_const_iterator",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{8};
  std::basic_const_iterator<std::vector<int>::iterator> it(v.begin());
  it = v.end();
  printf("%d\n", (int)(it == std::make_const_iterator(v.end()))); }'''),
 dict(slug="18-basic-const-iterator-assign", feature="std::basic_const_iterator assignment", paper="P2278R4", page="iterator/basic_const_iterator",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{8, 9};
  auto it = std::make_const_iterator(v.begin());
  auto jt = it; ++jt;
  it = jt;
  printf("%d\n", *it); }'''),
 dict(slug="19-basic-spanbuf-swap", feature="std::basic_spanbuf::swap", paper="P0448R4", page="io/basic_spanbuf/swap",
      code=r'''#include <spanstream>
#include <cstdio>
int main(){ char a[8], b[8];
  std::spanbuf s1(a), s2(b);
  s1 << 1; s2 << 2;
  s1.swap(s2);
  printf("[%s][%s]\n", a, b); }'''),
 dict(slug="20-basic-spanbuf-span", feature="std::basic_spanbuf::span", paper="P0448R4", page="io/basic_spanbuf/span",
      code=r'''#include <spanstream>
#include <cstdio>
int main(){ char a[8]; std::spanbuf s(a);
  s << 42;
  auto sp = s.span();
  printf("%zu\n", sp.size()); }'''),
]
