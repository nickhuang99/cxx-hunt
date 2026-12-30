// P2198R7: More freestanding facilities (functional/iterator/ranges/memory/... partial headers)
#include <functional>
#include <iterator>
#include <memory>
#include <cstdio>
int main(){
  auto f = std::plus<int>{}(2, 3);
  int a[3] = {1, 2, 3};
  std::size_t n = std::size(a);
  std::pointer_traits<int*>::element_type x = 4;
  printf("%d %zu %d\n", f, n, x);
}
