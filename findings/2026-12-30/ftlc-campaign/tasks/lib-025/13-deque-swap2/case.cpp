#include <deque>
#include <cstdio>
int main(){ std::deque<int> a{1,2}, b{5,6,7};
  swap(a, b);
  printf("%zu %d %zu\n", a.size(), a.back(), b.size()); }
