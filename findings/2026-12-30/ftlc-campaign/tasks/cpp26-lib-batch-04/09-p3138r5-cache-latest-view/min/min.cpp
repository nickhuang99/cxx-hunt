#include <ranges>
#include <vector>
int main() { std::vector<int> v{1, 2, 3}; auto r = std::views::cache_latest(v); (void)r; }
