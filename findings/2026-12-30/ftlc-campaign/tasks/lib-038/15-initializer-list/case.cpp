#include <initializer_list>
#include <cstdio>
int sum(std::initializer_list<int> l){ int s = 0; for (int x : l) s += x; return s; }
int main(){ auto l = {1, 2, 3, 4};
  printf("%d %zu %d\n", sum(l), l.size(), *l.begin()); }
