#include <flat_set>
#include <cstdio>
int main(){
  std::flat_set<int> a{1,2,3}, b{1,2,3}, c{1,2,4};
  auto r = (a <=> c);
  std::printf("eq=%d ne=%d lt=%d le=%d gt=%d cmp=%d\n",
    (int)(a==b), (int)(a!=b), (int)(a<c), (int)(a<=b), (int)(a>c), (int)(r<0));
  std::flat_set<int> e1, e2;
  std::printf("empty_eq=%d\n", (int)(e1==e2));
}
