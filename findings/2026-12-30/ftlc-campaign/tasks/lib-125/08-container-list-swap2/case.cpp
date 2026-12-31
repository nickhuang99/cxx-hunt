#include <list>
#include <cstdio>
int main(){
  std::list<int> a{1,2}, b{3,4,5};
  swap(a, b);
  std::printf("%zu %d %zu\n", a.size(), a.back(), b.size());
  return 0;
}
