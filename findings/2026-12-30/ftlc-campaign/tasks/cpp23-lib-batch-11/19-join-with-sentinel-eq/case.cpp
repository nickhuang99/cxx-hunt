// 19-join-with-sentinel-eq: operator==(join_with_view::iterator, join_with_view::sentinel) (P2441R2)
#include <ranges>
#include <vector>
#include <string>
#include <cstdio>
int main() {
    std::vector<std::string> v{"ab", "cd"};
    auto jw = v | std::views::join_with('-');
    auto it = jw.begin();
    auto se = jw.end();
    bool any = false;
    int n = 0;
    for (; !(it == se); ++it) { ++n; any = true; (void)it; }
    std::printf("n=%d at_end=%d neq=%d", n, (int)(it == se), (int)(it != se));
    // reversed argument order via != / == (sentinel-for iterator)
    std::printf(" sym=%d", (int)(jw.begin() != jw.end()));
    // sentinel and iterator with a const-range join_with
    auto const& cv = v;
    auto cjw = cv | std::views::join_with('-');
    auto cit = cjw.begin();
    auto cse = cjw.end();
    int cn = 0; for (; cit != cse; ++cit) ++cn;
    std::printf(" cn=%d same=%d\n", cn, (int)(any));
    return 0;
}
