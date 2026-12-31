#include <vector>
#include <cstdio>
int main(){
  std::vector<int> a{1,2}, b{3,4,5};
  swap(a, b);
  std::printf("%zu %d %zu %d\n", a.size(), a.front(), b.size(), b.back());
  return 0;
}
