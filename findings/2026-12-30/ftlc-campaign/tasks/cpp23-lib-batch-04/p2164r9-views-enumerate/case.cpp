#include <ranges>
#include <vector>
#include <cstdio>
// P2164R9: views::enumerate (index, value)
int main(){ std::vector<char> v{'a','b'}; for (auto [i,c] : v | std::views::enumerate) std::printf("%zu%c ", i, c); std::printf("\n"); }
