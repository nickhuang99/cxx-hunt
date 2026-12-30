#include <list>
#include <cstdio>
int main(){ std::list<int> a{1,2}, b{3,4,5}; std::swap(a,b);
  std::printf("a=%zu front=%d b=%zu back=%d\n", a.size(), a.front(), b.size(), b.back()); }
