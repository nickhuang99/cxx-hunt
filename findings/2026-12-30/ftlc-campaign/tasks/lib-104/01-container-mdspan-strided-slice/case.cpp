#include <mdspan>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5,6};
  std::mdspan m(v.data(), std::extents<int,2,3>{});
  auto s = std::strided_slice<std::dynamic_extent, 2, 1>{};
  std::printf("%d %zu\n", (int)(s.extent == std::dynamic_extent), (size_t)s.stride); }
