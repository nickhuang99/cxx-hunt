#include <set>
#include <cstdio>
int main(){ std::multiset<int> s; s.insert(2); s.insert(2); s.insert(1);
  printf("%zu %d\n", s.size(), *s.begin()); }
