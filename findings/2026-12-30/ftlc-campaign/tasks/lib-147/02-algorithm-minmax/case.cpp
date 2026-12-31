#include <algorithm>
#include <cstdio>
int main(){
  std::pair<int,int> p = std::minmax(3, 7);
  std::pair<int,int> q = std::minmax(3, 7, [](int a, int b){ return a > b; });
  std::printf("%d %d | %d %d\n", p.first, p.second, q.first, q.second);
}
