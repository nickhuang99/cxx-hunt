// 15-join-view: std::ranges::join_view / views::join (C++20 + C++23 DRs P2328R1 / P2325R3)
#include <ranges>
#include <vector>
#include <string>
#include <list>
#include <cstdio>
int main() {
    std::vector<std::vector<int>> vv{{1, 2}, {3}, {}, {4, 5}};
    auto j = vv | std::views::join;
    std::printf("join:");
    for (int x : j) std::printf(" %d", x);
    std::printf(" fwd=%d", (int)std::ranges::forward_range<decltype(j)>);
    std::vector<std::string> vs{"ab", "cd", "ef"};
    auto jc = vs | std::views::join;
    std::string out;
    for (char c : jc) out.push_back(c);
    std::printf(" str=%s", out.c_str());
    auto jl = std::vector<std::list<int>>{{1, 2}, {3}} | std::views::join;
    static_assert(std::ranges::forward_range<decltype(jl)>);
    std::printf(" list:");
    for (int x : jl) std::printf(" %d", x);
    static_assert(std::ranges::common_range<decltype(j)>);
    std::printf(" size=%zu", (size_t)std::ranges::distance(j));
    std::vector<std::vector<int>> ev;
    std::printf(" empty=%d", (int)(ev | std::views::join).empty());
    // prvalue inner ranges: join over transform that creates temporaries (P2328R1 rvalue-inner handling)
    auto pr = vv | std::views::transform([](auto&& inner) { return std::views::all(inner); }) | std::views::join;
    std::printf(" pr=");
    for (int x : pr) std::printf("%d", x);
    std::printf("\n");
    return 0;
}
