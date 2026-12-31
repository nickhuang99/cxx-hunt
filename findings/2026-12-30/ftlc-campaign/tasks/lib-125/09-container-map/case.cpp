#include <map>
#include <cstdio>
int main(){
  std::map<int,int> m;
  m[1] = 10; m.insert({2, 20});
  std::printf("%zu %d %d\n", m.size(), m.at(1), m[2]);
  return 0;
}
