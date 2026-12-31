#include <set>
#include <cstdio>
int main(){
  std::set<int> s{3,1,2};
  s.insert(2);
  std::printf("%zu %d %d\n", s.size(), *s.begin(), *s.rbegin());
  return 0;
}
