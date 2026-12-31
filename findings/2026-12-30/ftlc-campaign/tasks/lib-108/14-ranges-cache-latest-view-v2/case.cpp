#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3}; std::ranges::cache_latest_view v(a); std::printf("%zu\n", (size_t)v.size()); }
