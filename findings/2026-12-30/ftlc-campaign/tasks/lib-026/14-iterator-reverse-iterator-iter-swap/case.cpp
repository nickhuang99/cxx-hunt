#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3};
  std::ranges::iter_swap(std::make_reverse_iterator(v.end()), std::make_reverse_iterator(v.rend()));
  std::printf("v=%d,%d,%d\n", v[0], v[1], v[2]); }
