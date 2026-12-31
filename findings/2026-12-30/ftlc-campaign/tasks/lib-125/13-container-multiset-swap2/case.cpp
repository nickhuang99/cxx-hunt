#include <set>
#include <cstdio>
int main(){
  std::multiset<int> a{1,2,2}, b{3};
  swap(a, b);
  std::printf("%zu %d %zu\n", a.size(), *a.begin(), b.size());
  return 0;
}
