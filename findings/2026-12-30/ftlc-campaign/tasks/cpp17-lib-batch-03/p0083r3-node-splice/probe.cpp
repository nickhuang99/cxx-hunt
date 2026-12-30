// probe: self-merge no-op, multiset/unordered_map merge, extract missing key
#include <map>
#include <set>
#include <unordered_map>
#include <cstdio>
int main(){
  std::map<int,int> a{{1,1},{2,2}};
  a.merge(a);
  std::printf("%zu\n", a.size());
  std::set<int> s{1,2,3};
  s.merge(s);
  std::printf("%zu\n", s.size());
  auto nh2 = a.extract(999);
  std::printf("%d\n", (int)nh2.empty());
  std::multiset<int> m1{1,2,2}, m2{2,3};
  m1.merge(m2);
  std::printf("%zu %zu\n", m1.size(), m2.size());
  std::unordered_map<int,int> u1{{1,1}}, u2{{1,2},{2,3}};
  u2.merge(u1);
  std::printf("%zu %zu %d\n", u1.size(), u2.size(), u2[1]);
  auto nh = u2.extract(2);
  nh.key() = 9;
  u1.insert(std::move(nh));
  std::printf("%zu %d\n", u1.size(), u1.count(9) ? 1 : 0);
  return 0;
}
