#include <unordered_set>
#include <cstdio>
int main(){ std::unordered_multiset<int> s; s.insert(1); s.insert(1);
  printf("%zu %zu\n", s.size(), s.count(1)); }
