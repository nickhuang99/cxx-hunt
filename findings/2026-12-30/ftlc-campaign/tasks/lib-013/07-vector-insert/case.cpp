#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,4}; v.insert(v.begin() + 1, {2, 3});
  printf("%zu %d %d %d\n", v.size(), v[1], v[2], v[3]); }
