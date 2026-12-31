#include <unordered_map>
#include <cstdio>
int main(){ std::unordered_multimap<int,int> m; m.insert({1,10}); m.insert({1,20});
  std::printf("%zu %d\n", m.size(), (int)m.count(1)); }
