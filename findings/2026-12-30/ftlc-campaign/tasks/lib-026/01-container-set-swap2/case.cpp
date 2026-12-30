#include <set>
#include <cstdio>
int main(){ std::set<int> a{1,2,3}, b{4,5}; std::swap(a,b);
  std::printf("a=%zu b=%zu first=%d last=%d\n", a.size(), b.size(), *a.begin(), *b.rbegin()); }
