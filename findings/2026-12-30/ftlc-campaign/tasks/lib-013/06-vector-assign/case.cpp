#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; v.assign({7,8});
  printf("%zu %d %d\n", v.size(), v[0], v[1]); }
