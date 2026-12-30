#include <flat_set>
#include <cstdio>
int main(){
  std::flat_multiset<int> a{1,1,2};
  std::flat_multiset<int> b(std::sorted_equivalent, std::vector<int>{1,1,2});
  std::flat_multiset<int> c{1,2,2};
  std::printf("ab=%d ac=%d lt=%d\n", (int)(a==b), (int)(a==c), (int)(a<c));
}
