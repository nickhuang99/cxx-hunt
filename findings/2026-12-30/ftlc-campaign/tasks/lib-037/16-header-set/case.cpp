#include <set>
#include <cstdio>
int main(){ std::set<int> s{3,1,2,1};
  printf("%zu %d\n", s.size(), *s.begin()); }
