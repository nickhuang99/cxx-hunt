#include <unordered_map>
#include <cstdio>
int main(){ std::unordered_multimap<int,int> a{{1,2},{1,3}}, b{{4,5}};
  swap(a, b);
  printf("%zu %zu %d\n", a.size(), b.size(), (int)a.count(4)); }
