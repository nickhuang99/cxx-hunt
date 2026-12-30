#include <map>
#include <vector>
#include <string>
#include <functional>
#include <type_traits>
int main() {
    std::vector<std::pair<int, std::string>> v{{1, "a"}};
    std::multimap m(v.begin(), v.end(), std::greater<int>(),
                    std::allocator<std::pair<const int, std::string>>());
    static_assert(std::is_same_v<decltype(m), std::multimap<int, std::string, std::greater<int>,
        std::allocator<std::pair<const int, std::string>>>>);
    return m.size() == 1 ? 0 : 1;
}
