#include <unordered_set>
#include <cstdio>
int main(){
  std::unordered_set<int> a{1,2}, b{3,4,5};
  swap(a, b);
  std::printf("%zu %zu %d\n", a.size(), b.size(), a.count(3));
  return 0;
}
