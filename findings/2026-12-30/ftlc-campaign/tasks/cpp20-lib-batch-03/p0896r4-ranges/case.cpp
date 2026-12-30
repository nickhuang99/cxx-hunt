// P0896R4 — The One Ranges Proposal
// cppreference: ranges (algorithms, views, borrowed_iterator_t, iterator concepts)
#include <algorithm>
#include <array>
#include <cstdio>
#include <iterator>
#include <ranges>
#include <string>
#include <vector>

int main() {
    std::vector<int> v{5, 3, 9, 1, 7, 3};
    // ranges algorithms: sort, count, find, unique, erase
    std::ranges::sort(v);
    int cnt3 = (int)std::ranges::count(v, 3);
    auto it = std::ranges::find(v, 9);
    int fpos = (int)std::distance(v.begin(), it);

    // views: filter | transform | take, iota
    auto r = std::views::iota(1, 10)
           | std::views::filter([](int x){ return x % 2 == 0; })
           | std::views::transform([](int x){ return x * x; })
           | std::views::take(3);
    int sum = 0, n = 0;
    for (int x : r) { sum += x; ++n; }

    // concepts
    static_assert(std::input_or_output_iterator<decltype(v.begin())>);
    static_assert(std::indirectly_readable<decltype(v.begin())>);
    static_assert(std::random_access_iterator<decltype(v.begin())>);
    static_assert(std::sortable<decltype(v.begin())>);

    // ranges::equal on a span-like subrange
    std::array<int, 4> a{1, 2, 3, 4};
    bool eq = std::ranges::equal(std::views::take(a, 4), std::views::iota(1, 5));

    std::printf("sorted=%d,%d,%d,%d,%d,%d cnt3=%d fpos=%d sum=%d n=%d eq=%d\n",
                v[0], v[1], v[2], v[3], v[4], v[5], cnt3, fpos, sum, n, (int)eq);
    return 0;
}
