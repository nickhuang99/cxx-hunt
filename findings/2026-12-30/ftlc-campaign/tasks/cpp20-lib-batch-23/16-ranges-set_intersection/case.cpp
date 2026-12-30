#include <algorithm>
#include <cstdio>
#include <functional>
#include <vector>

int main() {
    std::vector<int> a{1, 3, 5, 7};
    std::vector<int> b{2, 3, 5, 8};
    std::vector<int> o(8, 0);
    auto r = std::ranges::set_intersection(a, b, o.begin());
    std::printf("i=");
    for (auto i = o.begin(); i != r.out; ++i) std::printf("%d,", *i);
    std::printf(" n=%ld\n", (long)(r.out - o.begin()));
    std::vector<int> d{7, 5, 3, 1};
    std::vector<int> e{8, 5, 3, 2};
    auto r2 = std::ranges::set_intersection(d, e, o.begin(), std::greater<>{});
    std::printf("desc=");
    for (auto i = o.begin(); i != r2.out; ++i) std::printf("%d,", *i);
    std::printf("\n");
    std::vector<int> dis{1, 2};
    std::vector<int> dis2{3, 4};
    auto r3 = std::ranges::set_intersection(dis, dis2, o.begin());
    std::printf("disjoint=%ld\n", (long)(r3.out - o.begin()));
    std::vector<int> dup{2, 2, 2};
    std::vector<int> dup2{2, 2};
    auto r4 = std::ranges::set_intersection(dup, dup2, o.begin());
    std::printf("dup=");
    for (auto i = o.begin(); i != r4.out; ++i) std::printf("%d,", *i);
    std::printf(" n=%ld\n", (long)(r4.out - o.begin()));
}
