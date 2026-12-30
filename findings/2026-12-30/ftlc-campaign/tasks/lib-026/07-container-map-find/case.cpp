#include <map>
#include <cstdio>
int main(){ std::map<int,int> m{{1,10},{2,20}};
  auto h = m.find(2); auto mis = m.find(3);
  std::printf("hit=%d val=%d miss=%d contains=%d\n", h!=m.end(), h!=m.end()?h->second:-1, mis==m.end(), (int)m.contains(1)); }
