#include <algorithm>
#include <cstdio>
#include <functional>
#include <vector>

int main() {
    std::vector<int> a{1, 3, 5, 7};
    std::vector<int> b{2, 3, 5, 8};
    std::vector<int> o(8, 0);
    auto r = std::ranges::set_difference(a, b, o.begin());
    std::printf("d=");
    for (auto i = o.begin(); i != r.out; ++i) std::printf("%d,", *i);
    std::printf(" n=%ld\n", (long)(r.out - o.begin()));
    auto r2 = std::ranges::set_difference(b, a, o.begin());
    std::printf("rev=");
    for (auto i = o.begin(); i != r2.out; ++i) std::printf("%d,", *i);
    std::printf("\n");
    std::vector<int> d{7, 5, 3, 1};
    std::vector<int> e{8, 5, 3, 2};
    auto r3 = std::ranges::set_difference(d, e, o.begin(), std::greater<>{});
    std::printf("desc=");
    for (auto i = o.begin(); i != r3.out; ++i) std::printf("%d,", *i);
    std::printf("\n");
    std::vector<int> same{4, 4};
    auto r4 = std::ranges::set_difference(same, same, o.begin());
    std::printf("same=%ld\n", (long)(r4.out - o.begin()));
    std::vector<int> empty;
    auto r5 = std::ranges::set_difference(empty, a, o.begin());
    std::printf("empty=%ld\n", (long)(r5.out - o.begin()));
}
