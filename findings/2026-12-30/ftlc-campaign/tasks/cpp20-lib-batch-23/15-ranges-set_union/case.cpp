#include <algorithm>
#include <cstdio>
#include <functional>
#include <vector>

struct R { int v; bool operator==(const R& o) const { return v == o.v; } };

int main() {
    std::vector<int> a{1, 3, 5, 7};
    std::vector<int> b{2, 3, 5, 8};
    std::vector<int> o(8, 0);
    auto r = std::ranges::set_union(a, b, o.begin());
    std::printf("u=");
    for (auto i = o.begin(); i != r.out; ++i) std::printf("%d,", *i);
    std::printf(" n=%ld\n", (long)(r.out - o.begin()));
    std::vector<int> d{7, 5, 3, 1};
    std::vector<int> e{8, 5, 3, 2};
    auto r2 = std::ranges::set_union(d, e, o.begin(), std::greater<>{});
    std::printf("desc=");
    for (auto i = o.begin(); i != r2.out; ++i) std::printf("%d,", *i);
    std::printf("\n");
    std::vector<int> empty;
    auto r3 = std::ranges::set_union(a, empty, o.begin());
    std::printf("empty=%ld\n", (long)(r3.out - o.begin()));
    std::vector<int> same{2, 2};
    auto r4 = std::ranges::set_union(same, same, o.begin());
    std::printf("same=");
    for (auto i = o.begin(); i != r4.out; ++i) std::printf("%d,", *i);
    std::printf(" n=%ld\n", (long)(r4.out - o.begin()));
}
