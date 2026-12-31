#include <unordered_set>
#include <cstdio>
int main(){ std::unordered_multiset<int> s{1,1,2}; std::unordered_multiset<int> c(s);
  std::printf("%zu\n", c.size()); }
