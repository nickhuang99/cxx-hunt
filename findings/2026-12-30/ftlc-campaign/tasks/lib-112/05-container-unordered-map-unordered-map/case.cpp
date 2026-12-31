#include <unordered_map>
#include <cstdio>
int main(){ std::unordered_map<int,int> m{{1,10},{2,20}}; std::unordered_map<int,int> c(m.begin(), m.end());
  std::printf("%zu %d\n", c.size(), c.at(2)); }
