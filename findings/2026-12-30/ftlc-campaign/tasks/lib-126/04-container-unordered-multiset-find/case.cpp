#include <unordered_set>
#include <cstdio>
int main(){
  std::unordered_multiset<int> s{1,2,2,3};
  std::printf("%d %d %d\n", (int)s.count(2), s.find(3) != s.end() ? 1 : 0, s.find(9) == s.end() ? 1 : 0);
  return 0;
}
