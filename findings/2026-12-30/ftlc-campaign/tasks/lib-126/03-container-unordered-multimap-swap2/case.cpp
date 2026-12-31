#include <unordered_map>
#include <cstdio>
int main(){
  std::unordered_multimap<int,int> a{{1,1}}, b{{2,2},{2,3}};
  swap(a, b);
  std::printf("%zu %zu %d\n", a.size(), b.size(), (int)a.count(2));
  return 0;
}
