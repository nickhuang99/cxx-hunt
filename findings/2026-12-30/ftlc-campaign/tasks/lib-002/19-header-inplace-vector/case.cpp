#include <inplace_vector>
#include <cstdio>
int main(){ std::inplace_vector<int, 3> v{1,2};
  v.push_back(3);
  printf("%zu %d %d\n", v.size(), v.back(), (int)v.at(0)); }
