#include <map>
#include <cstdio>
int main(){ std::map<int,int> a{{1,10}}, b{{2,20},{3,30}}; std::swap(a,b);
  std::printf("a=%zu b=%zu a0=%d\n", a.size(), b.size(), a.begin()->second); }
