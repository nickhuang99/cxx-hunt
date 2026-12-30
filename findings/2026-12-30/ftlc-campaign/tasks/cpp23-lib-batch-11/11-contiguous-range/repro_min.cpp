// std::vector<bool> is not a contiguous_range (iterator is a proxy, not contiguous_iterator)
#include <ranges>
#include <vector>
static_assert(!std::ranges::contiguous_range<std::vector<bool>>);
int main() {}
