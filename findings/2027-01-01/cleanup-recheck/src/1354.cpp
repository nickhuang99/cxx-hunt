#include <ranges>
#include <vector>
int main() { std::vector<int> v{1,2,3}; auto r = v | std::views::cache_latest | std::views::take(2); return (int)r.size() - 2; }
