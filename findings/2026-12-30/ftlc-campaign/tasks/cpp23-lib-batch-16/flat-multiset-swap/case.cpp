#include <flat_set>
#include <utility>
#include <cstdio>
int main(){
  std::flat_multiset<int> a{1,1,3}, b{7};
  swap(a,b);
  std::printf("a=%zu b=%zu a0=%d b0=%d\n", a.size(), b.size(), *a.begin(), *b.begin());
}
