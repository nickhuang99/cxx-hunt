#include <unordered_set>
#include <cstdio>
int main(){
  std::unordered_multiset<int> a{1,1,2}, b{3};
  swap(a, b);
  std::printf("%zu %d\n", a.size(), (int)b.count(1));
  return 0;
}
