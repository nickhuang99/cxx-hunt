#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; using CI = std::counted_iterator<std::vector<int>::iterator>;
  CI a{v.begin(), 3}, b{v.begin()+2, 1}; std::ranges::iter_swap(a, b);
  std::printf("v=%d,%d,%d\n", v[0], v[1], v[2]); }
