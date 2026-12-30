#include <list>
#include <cstdio>
int main(){ std::list<int> l{1,4}; l.insert(std::next(l.begin()), 2);
  printf("%zu %d\n", l.size(), *std::next(l.begin())); }
