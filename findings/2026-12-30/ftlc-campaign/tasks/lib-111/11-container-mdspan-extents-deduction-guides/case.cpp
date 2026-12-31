#include <mdspan>
#include <cstdio>
int main(){ std::extents e(2, 3); std::printf("%zu %zu\n", (size_t)e.rank(), (size_t)e.extent(1)); }
