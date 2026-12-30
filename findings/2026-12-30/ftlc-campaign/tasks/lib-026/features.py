STD = "c++20"
P = "N4861"
FEATURES = [
 dict(slug="01-container-set-swap2", feature="std::swap(std::set)", paper="N4861", page="container/set/swap2",
      code=r'''#include <set>
#include <cstdio>
int main(){ std::set<int> a{1,2,3}, b{4,5}; std::swap(a,b);
  std::printf("a=%zu b=%zu first=%d last=%d\n", a.size(), b.size(), *a.begin(), *b.rbegin()); }'''),
 dict(slug="02-container-set-find", feature="std::set::find", paper="N4861", page="container/set/find",
      code=r'''#include <set>
#include <string>
#include <cstdio>
int main(){ std::set<std::string> s{"beta","alpha","gamma"};
  auto hit = s.find("beta"); auto miss = s.find("delta");
  std::printf("hit=%d len=%zu miss=%d dist=%ld\n", hit!=s.end(), hit!=s.end()?hit->size():0, miss==s.end(), (long)std::distance(s.begin(), hit));
  std::set<std::string, std::less<>> t{"abc","xyz"};
  auto th = t.find("xyz"); std::printf("transparent=%d\n", th!=t.end()); }'''),
 dict(slug="03-container-list", feature="std::list", paper="N4861", page="container/list",
      code=r'''#include <list>
#include <cstdio>
int main(){ std::list<int> a{3,1,2,1}; a.sort(); a.unique(); a.reverse(); a.push_front(0); a.push_back(9);
  std::list<int> b{7,8}; b.splice(b.begin(), a, a.begin()); a.merge(b);
  std::printf("n=%zu:", a.size()); for(int x: a) std::printf(" %d", x); std::printf("\n"); }'''),
 dict(slug="04-container-list-swap2", feature="std::swap(std::list)", paper="N4861", page="container/list/swap2",
      code=r'''#include <list>
#include <cstdio>
int main(){ std::list<int> a{1,2}, b{3,4,5}; std::swap(a,b);
  std::printf("a=%zu front=%d b=%zu back=%d\n", a.size(), a.front(), b.size(), b.back()); }'''),
 dict(slug="05-container-map", feature="std::map", paper="N4861", page="container/map",
      code=r'''#include <map>
#include <string>
#include <cstdio>
int main(){ std::map<std::string,int> m; m["a"]=1; m.insert({"b",2}); m.emplace("c",3); m.insert_or_assign("a",10);
  auto n = m.extract("b"); if(!n.empty()) n.key()="bb"; m.insert(std::move(n));
  std::printf("n=%zu:", m.size()); for(auto& kv: m) std::printf(" %s=%d", kv.first.c_str(), kv.second); std::printf("\n"); }'''),
 dict(slug="06-container-map-swap2", feature="std::swap(std::map)", paper="N4861", page="container/map/swap2",
      code=r'''#include <map>
#include <cstdio>
int main(){ std::map<int,int> a{{1,10}}, b{{2,20},{3,30}}; std::swap(a,b);
  std::printf("a=%zu b=%zu a0=%d\n", a.size(), b.size(), a.begin()->second); }'''),
 dict(slug="07-container-map-find", feature="std::map::find", paper="N4861", page="container/map/find",
      code=r'''#include <map>
#include <cstdio>
int main(){ std::map<int,int> m{{1,10},{2,20}};
  auto h = m.find(2); auto mis = m.find(3);
  std::printf("hit=%d val=%d miss=%d contains=%d\n", h!=m.end(), h!=m.end()?h->second:-1, mis==m.end(), (int)m.contains(1)); }'''),
 dict(slug="08-container-unordered-multiset-swap2", feature="std::swap(std::unordered_multiset)", paper="N4861", page="container/unordered multiset/swap2",
      code=r'''#include <unordered_set>
#include <cstdio>
int main(){ std::unordered_multiset<int> a{1,1,2}, b{3}; std::swap(a,b);
  std::printf("a=%zu a3=%zu b=%zu b1=%zu\n", a.size(), a.count(3), b.size(), b.count(1)); }'''),
 dict(slug="09-container-unordered-multiset-find", feature="std::unordered_multiset::find", paper="N4861", page="container/unordered multiset/find",
      code=r'''#include <unordered_set>
#include <cstdio>
int main(){ std::unordered_multiset<int> s{5,5,7};
  auto h = s.find(5); auto mis = s.find(6);
  std::printf("hit=%d val=%d miss=%d cnt=%zu\n", h!=s.end(), h!=s.end()?*h:-1, mis==s.end(), s.count(5)); }'''),
 dict(slug="10-container-vector", feature="std::vector", paper="N4861", page="container/vector",
      code=r'''#include <vector>
#include <cstdio>
int main(){ std::vector<int> v; v.reserve(4); v.push_back(1); v.insert(v.end(), 2, 5); v.erase(v.begin());
  v.pop_back(); v.shrink_to_fit(); int* p = v.data();
  std::printf("n=%zu cap=%zu first=%d ptr=%d\n", v.size(), v.capacity(), v.front(), p==nullptr?0:1); }'''),
 dict(slug="11-container-vector-swap2", feature="std::swap(std::vector)", paper="N4861", page="container/vector/swap2",
      code=r'''#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3}, b{9}; auto da=a.data(); std::swap(a,b);
  std::printf("a=%zu b=%zu moved=%d\n", a.size(), b.size(), (int)(b.data()==da)); }'''),
 dict(slug="12-iterator-reverse-iterator-operator-cmp", feature="std::reverse_iterator operator cmp", paper="N4861", page="iterator/reverse iterator/operator cmp",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4};
  std::reverse_iterator<std::vector<int>::iterator> r1(v.end()), r2(v.begin());
  std::printf("lt=%d ne=%d eq=%d le=%d\n", r1<r2, r1!=r2, r1==r1, r1<=r2); }'''),
 dict(slug="13-iterator-reverse-iterator-iter-move", feature="std::ranges::iter_move(std::reverse_iterator)", paper="N4861", page="iterator/reverse iterator/iter move",
      code=r'''#include <iterator>
#include <string>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::string> v{"aa","bb","cc"};
  auto r = std::make_reverse_iterator(v.end());
  std::string s = std::ranges::iter_move(r);
  std::printf("moved=[%s] src=[%s]\n", s.c_str(), v.back().c_str()); }'''),
 dict(slug="14-iterator-reverse-iterator-iter-swap", feature="std::ranges::iter_swap(std::reverse_iterator)", paper="N4861", page="iterator/reverse iterator/iter swap",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3};
  std::ranges::iter_swap(std::make_reverse_iterator(v.end()), std::make_reverse_iterator(v.rend()));
  std::printf("v=%d,%d,%d\n", v[0], v[1], v[2]); }'''),
 dict(slug="15-iterator-counted-iterator-operator-cmp", feature="std::counted_iterator operator cmp", paper="P0896R4", page="iterator/counted iterator/operator cmp",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3,4}; using CI = std::counted_iterator<int*>;
  CI x{a,4}, y{a,4}, z{a+1,4};
  std::printf("eq=%d ne=%d lt=%d gt=%d\n", x==y, x!=z, x<z, z>x); }'''),
 dict(slug="16-iterator-counted-iterator-operator-cmp2", feature="std::counted_iterator operator cmp (default_sentinel)", paper="P0896R4", page="iterator/counted iterator/operator cmp2",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3}; using CI = std::counted_iterator<int*>;
  CI it1{a,3}, it0{a,0};
  std::printf("ne=%d eq=%d rev=%d\n", it1!=std::default_sentinel, it0==std::default_sentinel, std::default_sentinel==it0); }'''),
 dict(slug="17-iterator-counted-iterator-operator-plus", feature="std::counted_iterator operator+ (n + it)", paper="P0896R4", page="iterator/counted iterator/operator+",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={10,20,30,40}; std::counted_iterator<int*> it{a,4};
  auto j = 2 + it; auto k = it + 3;
  std::printf("j=%d jc=%ld k=%d kc=%ld\n", *j, (long)j.count(), *k, (long)k.count()); }'''),
 dict(slug="18-iterator-counted-iterator-operator-minus", feature="std::counted_iterator operator- (it - n)", paper="P0896R4", page="iterator/counted iterator/operator-",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={10,20,30,40}; std::counted_iterator<int*> it{a+3,1};
  auto j = it - 2;
  std::printf("j=%d jc=%ld\n", *j, (long)j.count()); }'''),
 dict(slug="19-iterator-counted-iterator-operator-minus-2", feature="std::counted_iterator operator- (default_sentinel)", paper="P0896R4", page="iterator/counted iterator/operator-2",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3,4}; std::counted_iterator<int*> it{a,3};
  auto d1 = it - std::default_sentinel; auto d2 = std::default_sentinel - it;
  std::printf("d1=%ld d2=%ld\n", (long)d1, (long)d2); }'''),
 dict(slug="20-iterator-counted-iterator-iter-move", feature="std::ranges::iter_move(std::counted_iterator)", paper="P0896R4", page="iterator/counted iterator/iter move",
      code=r'''#include <iterator>
#include <string>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::string> v{"xy","zz"}; std::counted_iterator<std::vector<std::string>::iterator> it{v.begin(), 2};
  std::string s = std::ranges::iter_move(it);
  std::printf("moved=[%s] src=[%s] cnt=%ld\n", s.c_str(), v[0].c_str(), (long)it.count()); }'''),
]
