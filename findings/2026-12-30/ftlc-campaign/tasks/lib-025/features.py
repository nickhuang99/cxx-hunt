STD = "c++20"
FEATURES = [
 dict(slug="01-named-req", feature="named requirements: LegacyIterator / iterator_traits", paper="N/A", page="named_req",
      code=r'''#include <iterator>
#include <type_traits>
#include <cstdio>
int main(){ using T = int*;
  printf("%d %d %d\n",
    (int)std::is_same_v<std::iterator_traits<T>::iterator_category, std::random_access_iterator_tag>,
    (int)std::is_same_v<std::iterator_traits<T>::difference_type, std::ptrdiff_t>,
    (int)std::is_default_constructible_v<T>); }'''),
 dict(slug="02-container", feature="containers library: vector/list/map basics", paper="N/A", page="container",
      code=r'''#include <vector>
#include <list>
#include <map>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; std::list<int> l{4,5}; std::map<int,int> m; m[1]=7; m[2]=8;
  printf("%zu %zu %zu %d\n", v.size(), l.size(), m.size(), m[2]); }'''),
 dict(slug="03-stack-swap2", feature="std::swap(std::stack)", paper="N/A", page="container/stack/swap2",
      code=r'''#include <stack>
#include <cstdio>
int main(){ std::stack<int> a, b; a.push(1); a.push(2); b.push(9);
  swap(a, b);
  printf("%zu %d %zu\n", a.size(), a.top(), b.size()); }'''),
 dict(slug="04-unordered-map-swap2", feature="std::swap(std::unordered_map)", paper="N/A", page="container/unordered_map/swap2",
      code=r'''#include <unordered_map>
#include <cstdio>
int main(){ std::unordered_map<int,int> a{{1,2},{3,4}}, b{{5,6}};
  swap(a, b);
  printf("%zu %d %zu %d\n", a.size(), a[5], b.size(), b[3]); }'''),
 dict(slug="05-unordered-map-find", feature="std::unordered_map::find", paper="N/A", page="container/unordered_map/find",
      code=r'''#include <unordered_map>
#include <cstdio>
int main(){ std::unordered_map<int,int> m{{1,10},{2,20}};
  auto it = m.find(2); auto no = m.find(3);
  printf("%d %d %d\n", (int)(it != m.end()), it->second, (int)(no == m.end())); }'''),
 dict(slug="06-span-size", feature="std::span::size", paper="P0122R7", page="container/span/size",
      code=r'''#include <span>
#include <cstdio>
int main(){ int a[4] = {1,2,3,4}; std::span<int> s(a);
  std::span<int, 3> f(a, 3);
  printf("%zu %zu %d\n", s.size(), f.size(), (int)s.empty()); }'''),
 dict(slug="07-subrange-get", feature="std::ranges::get(std::ranges::subrange)", paper="P0896R4", page="ranges/subrange/get",
      code=r'''#include <ranges>
#include <cstdio>
int main(){ int a[5] = {10,20,30,40,50}; std::ranges::subrange r(a, a + 3);
  auto it = get<0>(r); auto se = get<1>(r);
  printf("%d %td\n", *it, se - it); }'''),
 dict(slug="08-subrange-tuple-size", feature="std::tuple_size<std::ranges::subrange>", paper="P0896R4", page="ranges/subrange/tuple_size",
      code=r'''#include <ranges>
#include <tuple>
#include <cstdio>
int main(){ int a[3] = {1,2,3}; using R = std::ranges::subrange<int*>;
  R r(a, a + 3);
  printf("%zu %d\n", std::tuple_size<R>::value, (int)std::tuple_size_v<R>); }'''),
 dict(slug="09-array-swap2", feature="std::swap(std::array)", paper="N/A", page="container/array/swap2",
      code=r'''#include <array>
#include <cstdio>
int main(){ std::array<int,3> a{1,2,3}, b{4,5,6};
  swap(a, b);
  printf("%d %d %zu\n", a[0], b[0], a.size()); }'''),
 dict(slug="10-unordered-set-swap2", feature="std::swap(std::unordered_set)", paper="N/A", page="container/unordered_set/swap2",
      code=r'''#include <unordered_set>
#include <cstdio>
int main(){ std::unordered_set<int> a{1,2}, b{7,8,9};
  swap(a, b);
  printf("%zu %zu %d\n", a.size(), b.size(), (int)a.count(8)); }'''),
 dict(slug="11-unordered-set-find", feature="std::unordered_set::find", paper="N/A", page="container/unordered_set/find",
      code=r'''#include <unordered_set>
#include <cstdio>
int main(){ std::unordered_set<int> s{4,5,6};
  auto it = s.find(5); auto no = s.find(9);
  printf("%d %d %d\n", (int)(it != s.end()), *it, (int)(no == s.end())); }'''),
 dict(slug="12-deque", feature="std::deque basics", paper="N/A", page="container/deque",
      code=r'''#include <deque>
#include <cstdio>
int main(){ std::deque<int> d{2,3}; d.push_front(1); d.push_back(4);
  printf("%zu %d %d %d\n", d.size(), d.front(), d[1], d.back()); }'''),
 dict(slug="13-deque-swap2", feature="std::swap(std::deque)", paper="N/A", page="container/deque/swap2",
      code=r'''#include <deque>
#include <cstdio>
int main(){ std::deque<int> a{1,2}, b{5,6,7};
  swap(a, b);
  printf("%zu %d %zu\n", a.size(), a.back(), b.size()); }'''),
 dict(slug="14-queue-swap2", feature="std::swap(std::queue)", paper="N/A", page="container/queue/swap2",
      code=r'''#include <queue>
#include <cstdio>
int main(){ std::queue<int> a, b; a.push(1); b.push(8); b.push(9);
  swap(a, b);
  printf("%zu %d %zu\n", a.size(), a.front(), b.size()); }'''),
 dict(slug="15-forward-list-swap2", feature="std::swap(std::forward_list)", paper="N/A", page="container/forward_list/swap2",
      code=r'''#include <forward_list>
#include <cstdio>
int main(){ std::forward_list<int> a{1,2}, b{7,8,9};
  swap(a, b);
  int n = 0; for (int x : a) n += x;
  printf("%d %d\n", n, (int)*a.begin()); }'''),
 dict(slug="16-unordered-multimap-swap2", feature="std::swap(std::unordered_multimap)", paper="N/A", page="container/unordered_multimap/swap2",
      code=r'''#include <unordered_map>
#include <cstdio>
int main(){ std::unordered_multimap<int,int> a{{1,2},{1,3}}, b{{4,5}};
  swap(a, b);
  printf("%zu %zu %d\n", a.size(), b.size(), (int)a.count(4)); }'''),
 dict(slug="17-unordered-multimap-find", feature="std::unordered_multimap::find", paper="N/A", page="container/unordered_multimap/find",
      code=r'''#include <unordered_map>
#include <cstdio>
int main(){ std::unordered_multimap<int,int> m{{1,10},{1,11},{2,20}};
  auto it = m.find(1); auto no = m.find(9);
  printf("%d %d %d\n", (int)(it != m.end()), it->first, (int)(no == m.end())); }'''),
 dict(slug="18-multiset-swap2", feature="std::swap(std::multiset)", paper="N/A", page="container/multiset/swap2",
      code=r'''#include <set>
#include <cstdio>
int main(){ std::multiset<int> a{1,1,2}, b{9};
  swap(a, b);
  printf("%zu %zu %d\n", a.size(), b.size(), (int)*a.begin()); }'''),
 dict(slug="19-multiset-find", feature="std::multiset::find", paper="N/A", page="container/multiset/find",
      code=r'''#include <set>
#include <cstdio>
int main(){ std::multiset<int> s{1,2,2,3};
  auto it = s.find(2); auto no = s.find(9);
  printf("%d %d %d\n", (int)(it != s.end()), *it, (int)(no == s.end())); }'''),
 dict(slug="20-set", feature="std::set basics", paper="N/A", page="container/set",
      code=r'''#include <set>
#include <cstdio>
int main(){ std::set<int> s{3,1,2,2}; s.insert(0);
  printf("%zu %d %d\n", s.size(), *s.begin(), *s.rbegin()); }'''),
]
