#include <set>
#include <cstdio>
int main(){ std::multiset<int> s{1,2,2,3};
  auto it = s.find(2); auto no = s.find(9);
  printf("%d %d %d\n", (int)(it != s.end()), *it, (int)(no == s.end())); }
