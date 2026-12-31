#include <set>
#include <cstdio>
int main(){
  std::set<int> a{1,2}, b{3,4,5};
  swap(a, b);
  std::printf("%zu %zu %d\n", a.size(), b.size(), *a.begin());
  return 0;
}
