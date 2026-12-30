// 16-join-with-iter-eq: operator==(join_with_view::iterator, join_with_view::iterator) (P2441R2)
#include <ranges>
#include <vector>
#include <string>
#include <cstdio>
int main() {
    std::vector<std::string> v{"ab", "cd", "ef"};
    auto jw = v | std::views::join_with('-');
    auto it1 = jw.begin();
    auto it2 = jw.begin();
    std::printf("eq=%d neq=%d", (int)(it1 == it2), (int)(it1 != it2));
    ++it2;
    std::printf(" after=%d neq=%d", (int)(it1 == it2), (int)(it1 != it2));
    auto nx = std::ranges::next(jw.begin());
    std::printf(" next_eq=%d", (int)(nx == it2));
    int n = 0;
    for (auto i = jw.begin(); i != jw.end(); ++i) ++n;
    std::printf(" n=%d last_eq=%d\n", n, (int)(jw.begin() == jw.end()));
    return 0;
}
