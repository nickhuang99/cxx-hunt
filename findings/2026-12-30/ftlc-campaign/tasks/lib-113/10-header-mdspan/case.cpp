#include <mdspan>
#include <cstdio>
#include <vector>
int main(){ std::vector<int> v{1,2,3,4,5,6}; std::mdspan<int, std::extents<int,2,3>> m(v.data());
  std::printf("%d %d %d %zu\n", m[0,0], m[1,2], m[0,1], (size_t)m.extent(1)); }
