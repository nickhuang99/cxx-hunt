#include <unordered_map>
#include <cstdio>
int main(){ std::unordered_multimap<int,int> m{{1,10},{1,20}}; std::unordered_multimap<int,int> c(m);
  std::printf("%zu\n", c.size()); }
