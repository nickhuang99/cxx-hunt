#include <set>
#include <cstdio>
int main(){
  std::multiset<int> s{1,2,2,3};
  auto rng = s.equal_range(2);
  std::printf("%d %d %d\n", s.count(2), *s.find(3), (int)std::distance(rng.first, rng.second));
  return 0;
}
