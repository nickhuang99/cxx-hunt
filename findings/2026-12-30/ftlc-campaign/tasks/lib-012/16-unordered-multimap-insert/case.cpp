#include <unordered_map>
#include <cstdio>
int main(){ std::unordered_multimap<int,int> m; m.insert({1,2}); m.insert({1,3});
  printf("%zu %zu\n", m.size(), m.count(1)); }
