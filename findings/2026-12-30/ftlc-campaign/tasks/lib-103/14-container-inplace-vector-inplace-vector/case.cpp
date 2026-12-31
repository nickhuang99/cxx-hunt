#include <inplace_vector>
#include <cstdio>
int main(){ std::inplace_vector<int, 4> v{1,2,3};
  printf("%zu %zu %d\n", v.size(), v.capacity(), v[2]); }
