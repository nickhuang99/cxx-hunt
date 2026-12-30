#include <unordered_set>
#include <cstdio>
int main(){ std::unordered_set<int> s{4,5,6};
  auto it = s.find(5); auto no = s.find(9);
  printf("%d %d %d\n", (int)(it != s.end()), *it, (int)(no == s.end())); }
