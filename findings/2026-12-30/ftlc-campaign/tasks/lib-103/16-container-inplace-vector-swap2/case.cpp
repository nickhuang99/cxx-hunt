#include <inplace_vector>
#include <cstdio>
int main(){ std::inplace_vector<int,4> a{1,2}, b{3,4,5};
  std::swap(a, b);
  printf("%zu %zu %d %d\n", a.size(), b.size(), a[0], b[0]); }
