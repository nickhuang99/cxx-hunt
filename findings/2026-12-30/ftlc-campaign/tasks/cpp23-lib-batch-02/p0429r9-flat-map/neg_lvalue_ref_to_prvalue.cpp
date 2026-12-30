#include <flat_map>
#include <cstdio>
int main(){
  std::flat_map<int,int> fm{{1,2}};
  auto it = fm.begin();
  auto& r = *it;
  std::printf("%d %d\n", r.first, r.second);
}
