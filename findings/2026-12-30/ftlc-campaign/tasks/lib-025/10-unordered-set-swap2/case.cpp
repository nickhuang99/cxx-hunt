#include <unordered_set>
#include <cstdio>
int main(){ std::unordered_set<int> a{1,2}, b{7,8,9};
  swap(a, b);
  printf("%zu %zu %d\n", a.size(), b.size(), (int)a.count(8)); }
