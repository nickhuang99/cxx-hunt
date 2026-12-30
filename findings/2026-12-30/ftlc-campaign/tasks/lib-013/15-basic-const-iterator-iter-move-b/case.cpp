#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{6};
  auto it = std::make_const_iterator(v.begin());
  int x = std::iter_move(it);
  printf("%d\n", x); }
