#include <inplace_vector>
#include <cstdio>
int main(){ std::inplace_vector<int,8> v{1,2,3,2,4,2};
  auto n1 = std::erase(v, 2);
  auto n2 = std::erase_if(v, [](int x){ return x > 3; });
  printf("%zu %zu %zu %d\n", n1, n2, v.size(), v.back()); }
