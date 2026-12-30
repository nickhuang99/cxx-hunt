#include <flat_map>
#include <cstdio>
int main(){ std::flat_map<int, int> m; m[2] = 4; m[1] = 3;
  printf("%zu %d %d\n", m.size(), m.begin()->first, m.begin()->second); }
