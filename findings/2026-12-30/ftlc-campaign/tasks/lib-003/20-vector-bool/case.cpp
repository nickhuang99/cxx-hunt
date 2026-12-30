#include <vector>
#include <cstdio>
int main(){ std::vector<bool> v(5, false);
  v[1] = true; v.push_back(true);
  int c = 0; for (bool b : v) c += b;
  printf("%zu %d %d\n", v.size(), c, (int)v[1]); }
