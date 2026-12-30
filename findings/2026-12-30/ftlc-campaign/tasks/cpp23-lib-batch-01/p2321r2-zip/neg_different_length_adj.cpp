// P2321R2 boundary: adjacent<2> on an empty range yields an empty view
#include <ranges>
#include <vector>
#include <cstdio>
int main() { std::vector<int> e; std::printf("%d\n", (int)std::ranges::distance(std::views::adjacent<2>(e))); }
