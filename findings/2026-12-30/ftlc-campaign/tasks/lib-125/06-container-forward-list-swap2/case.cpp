#include <forward_list>
#include <cstdio>
int main(){
  std::forward_list<int> a{1,2}, b{3,4,5};
  swap(a, b);
  std::printf("%d %d %d\n", a.front(), b.front(), (int)std::distance(a.begin(), a.end()));
  return 0;
}
