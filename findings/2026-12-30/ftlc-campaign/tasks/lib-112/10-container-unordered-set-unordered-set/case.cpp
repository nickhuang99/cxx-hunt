#include <unordered_set>
#include <cstdio>
int main(){ std::unordered_set<int> s{1,2,3}; std::unordered_set<int> c(s.begin(), s.end());
  std::printf("%zu %d\n", c.size(), (int)c.count(2)); }
