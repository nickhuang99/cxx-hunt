#include <set>
#include <cstdio>
int main(){ std::set<int> s; auto [it, ok] = s.insert(3); s.insert(3);
  printf("%d %zu\n", (int)ok, s.size()); }
