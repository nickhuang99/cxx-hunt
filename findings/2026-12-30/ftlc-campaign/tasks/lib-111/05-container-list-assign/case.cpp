#include <list>
#include <cstdio>
int main(){ std::list<int> l{1,2}; l.assign(3, 5);
  int s = 0; for (int x : l) s += x; printf("%zu %d\n", l.size(), s); }
