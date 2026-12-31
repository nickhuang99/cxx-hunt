#include <set>
#include <cstdio>
int main(){
  std::set<int> s{1,2,3};
  std::printf("%d %d\n", s.find(3) != s.end() ? 1 : 0, s.find(9) == s.end() ? 1 : 0);
  return 0;
}
