#include <flat_map>
#include <cstdio>
int main(){ std::flat_map<int,int> m; m[2]=20; m[1]=10; m[3]=30;
  int s=0; for (auto kv : m) s += kv.first*100 + kv.second;
  std::printf("%zu %d %d\n", m.size(), m.begin()->first, s); }
