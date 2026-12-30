#include <set>
#include <vector>
#include <functional>
#include <type_traits>
int main() {
    std::vector<int> v{1, 2};
    std::multiset m(v.begin(), v.end(), std::greater<int>(), std::allocator<int>());
    static_assert(std::is_same_v<decltype(m), std::multiset<int, std::greater<int>, std::allocator<int>>>);
    return m.size() == 2 ? 0 : 1;
}
