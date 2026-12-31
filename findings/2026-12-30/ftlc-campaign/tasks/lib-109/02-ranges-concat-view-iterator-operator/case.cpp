#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{3,4}; auto v = std::views::concat(a); std::printf("%d\n", *v.begin()); }
