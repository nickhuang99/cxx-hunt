#include <set>
#include <cstdio>
int main(){ std::multiset<int> a{1,1,2}, b{9};
  swap(a, b);
  printf("%zu %zu %d\n", a.size(), b.size(), (int)*a.begin()); }
