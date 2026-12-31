#include <map>
#include <cstdio>
int main(){ std::map<int,int> m{{1,10},{2,20}}; m[3]=30;
  std::printf("%zu %d %d\n", m.size(), m.at(2), m.count(9)); }
