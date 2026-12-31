#include <unordered_set>
#include <cstdio>
int main(){
  std::unordered_set<int> s{1,2,3};
  std::printf("%d %d\n", s.find(2) != s.end() ? 1 : 0, s.find(7) == s.end() ? 1 : 0);
  return 0;
}
