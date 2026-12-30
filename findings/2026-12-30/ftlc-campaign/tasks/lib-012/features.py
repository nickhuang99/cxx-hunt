STD = "c++23"
FEATURES = [
 dict(slug="01-is-implicit-lifetime", feature="std::is_implicit_lifetime", paper="P2674R1", page="types/is_implicit_lifetime",
      code=r'''#include <type_traits>
#include <cstdio>
struct A { int x; };
struct B { B(); ~B(); };
int main(){ printf("%d %d\n", (int)std::is_implicit_lifetime_v<A>, (int)std::is_implicit_lifetime_v<B>); }'''),
 dict(slug="02-is-scoped-enum", feature="std::is_scoped_enum", paper="P2098R1", page="types/is_scoped_enum",
      code=r'''#include <type_traits>
#include <cstdio>
enum E { a }; enum class S { b };
int main(){ printf("%d %d\n", (int)std::is_scoped_enum_v<E>, (int)std::is_scoped_enum_v<S>); }'''),
 dict(slug="03-reference-constructs-from-temporary", feature="std::reference_constructs_from_temporary", paper="P2255R2", page="types/reference_constructs_from_temporary",
      code=r'''#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d\n", (int)std::reference_constructs_from_temporary_v<const int&, int>,
   (int)std::reference_constructs_from_temporary_v<int&, int>); }'''),
 dict(slug="04-reference-converts-from-temporary", feature="std::reference_converts_from_temporary", paper="P2255R2", page="types/reference_converts_from_temporary",
      code=r'''#include <type_traits>
#include <cstdio>
int main(){ printf("%d\n", (int)std::reference_converts_from_temporary_v<const double&, int>); }'''),
 dict(slug="05-named-req", feature="Named requirements index (C++23)", paper="N/A", page="named_req",
      code=r'''#include <concepts>
#include <cstdio>
int main(){ printf("%d\n", (int)std::equality_comparable<int>); }'''),
 dict(slug="06-deque-emplace-back", feature="std::deque::emplace_back", paper="N/A (C++11)", page="container/deque/emplace_back",
      code=r'''#include <deque>
#include <cstdio>
int main(){ std::deque<int> d; d.emplace_back(3); d.push_back(4);
  printf("%zu %d\n", d.size(), d.back()); }'''),
 dict(slug="07-deque-emplace-front", feature="std::deque::emplace_front", paper="N/A (C++11)", page="container/deque/emplace_front",
      code=r'''#include <deque>
#include <cstdio>
int main(){ std::deque<int> d; d.emplace_front(3); printf("%d\n", d.front()); }'''),
 dict(slug="08-deque-assign", feature="std::deque::assign", paper="N/A", page="container/deque/assign",
      code=r'''#include <deque>
#include <cstdio>
int main(){ std::deque<int> d{1,2,3}; d.assign(4, 7);
  printf("%zu %d %d\n", d.size(), d.front(), d.back()); }'''),
 dict(slug="09-deque-insert", feature="std::deque::insert", paper="N/A", page="container/deque/insert",
      code=r'''#include <deque>
#include <cstdio>
int main(){ std::deque<int> d{1,4}; d.insert(d.begin() + 1, 3);
  printf("%zu %d %d\n", d.size(), d[1], d[2]); }'''),
 dict(slug="10-priority-queue-uses-allocator", feature="std::uses_allocator<std::priority_queue>", paper="N/A", page="container/priority_queue/uses_allocator",
      code=r'''#include <queue>
#include <cstdio>
int main(){ printf("%d\n", (int)std::uses_allocator_v<std::priority_queue<int>, std::allocator<int>>); }'''),
 dict(slug="11-priority-queue-push-range", feature="std::priority_queue::push_range", paper="P1206R7", page="container/priority_queue/push",
      code=r'''#include <queue>
#include <vector>
#include <cstdio>
int main(){ std::priority_queue<int> q; std::vector<int> v{3,1,2};
  q.push_range(v);
  printf("%zu %d\n", q.size(), q.top()); }'''),
 dict(slug="12-queue-uses-allocator", feature="std::uses_allocator<std::queue>", paper="N/A", page="container/queue/uses_allocator",
      code=r'''#include <queue>
#include <cstdio>
int main(){ printf("%d\n", (int)std::uses_allocator_v<std::queue<int>, std::allocator<int>>); }'''),
 dict(slug="13-queue-push-range", feature="std::queue::push_range", paper="P1206R7", page="container/queue/push",
      code=r'''#include <queue>
#include <vector>
#include <cstdio>
int main(){ std::queue<int> q; std::vector<int> v{4,5,6};
  q.push_range(v);
  printf("%zu %d %d\n", q.size(), q.front(), q.back()); }'''),
 dict(slug="14-forward-list-erase-after", feature="std::forward_list::erase_after", paper="N/A", page="container/forward_list/erase_after",
      code=r'''#include <forward_list>
#include <cstdio>
int main(){ std::forward_list<int> f{1,2,3,4};
  auto it = f.erase_after(f.begin());
  printf("%d\n", *it); }'''),
 dict(slug="15-forward-list-assign", feature="std::forward_list::assign", paper="N/A", page="container/forward_list/assign",
      code=r'''#include <forward_list>
#include <cstdio>
int main(){ std::forward_list<int> f{1,2}; f.assign(3, 9);
  int n = 0; for (int x : f) n += x;
  printf("%d\n", n); }'''),
 dict(slug="16-unordered-multimap-insert", feature="std::unordered_multimap::insert", paper="N/A", page="container/unordered_multimap/insert",
      code=r'''#include <unordered_map>
#include <cstdio>
int main(){ std::unordered_multimap<int,int> m; m.insert({1,2}); m.insert({1,3});
  printf("%zu %zu\n", m.size(), m.count(1)); }'''),
 dict(slug="17-multiset-insert", feature="std::multiset::insert", paper="N/A", page="container/multiset/insert",
      code=r'''#include <set>
#include <cstdio>
int main(){ std::multiset<int> s; s.insert(2); s.insert(2); s.insert(1);
  printf("%zu %d\n", s.size(), *s.begin()); }'''),
 dict(slug="18-set-insert", feature="std::set::insert", paper="N/A", page="container/set/insert",
      code=r'''#include <set>
#include <cstdio>
int main(){ std::set<int> s; auto [it, ok] = s.insert(3); s.insert(3);
  printf("%d %zu\n", (int)ok, s.size()); }'''),
 dict(slug="19-list-emplace-back", feature="std::list::emplace_back", paper="N/A (C++11)", page="container/list/emplace_back",
      code=r'''#include <list>
#include <cstdio>
int main(){ std::list<int> l; l.emplace_back(4); printf("%d\n", l.back()); }'''),
 dict(slug="20-list-emplace-front", feature="std::list::emplace_front", paper="N/A (C++11)", page="container/list/emplace_front",
      code=r'''#include <list>
#include <cstdio>
int main(){ std::list<int> l; l.emplace_front(4); printf("%d\n", l.front()); }'''),
]
