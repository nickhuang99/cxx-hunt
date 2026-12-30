#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{5};
  auto it = std::make_const_iterator(v.begin());
  printf("%d\n", std::ranges::iter_move(it)); }
