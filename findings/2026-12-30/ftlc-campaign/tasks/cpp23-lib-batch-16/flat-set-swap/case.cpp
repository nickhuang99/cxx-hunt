#include <flat_set>
#include <utility>
#include <cstdio>
int main(){
  std::flat_set<int> a{1,2,3}, b{7,8};
  std::printf("nothrow_swap=%d\n", (int)noexcept(std::swap(a,b)));
  swap(a,b);
  std::printf("a=%zu b=%zu top_a=%d top_b=%d\n", a.size(), b.size(), *a.begin(), *b.begin());
}
