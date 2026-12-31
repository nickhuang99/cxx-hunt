#include <set>
#include <vector>
#include <functional>
#include <type_traits>
int main() {
    std::vector<int> v{1, 2};
    std::set s(v.begin(), v.end(), std::greater<int>(), std::allocator<int>());
    static_assert(std::is_same_v<decltype(s), std::set<int, std::greater<int>, std::allocator<int>>>);
    return s.size() == 2 ? 0 : 1;
}
