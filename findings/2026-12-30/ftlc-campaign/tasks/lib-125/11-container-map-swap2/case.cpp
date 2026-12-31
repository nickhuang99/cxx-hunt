#include <map>
#include <cstdio>
int main(){
  std::map<int,int> a{{1,1}}, b{{2,2},{3,3}};
  swap(a, b);
  std::printf("%zu %d %zu\n", a.size(), a.begin()->first, b.size());
  return 0;
}
