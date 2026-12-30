#include <unordered_map>
#include <cstdio>
int main(){ std::unordered_map<int,int> a{{1,2},{3,4}}, b{{5,6}};
  swap(a, b);
  printf("%zu %d %zu %d\n", a.size(), a[5], b.size(), b[3]); }
