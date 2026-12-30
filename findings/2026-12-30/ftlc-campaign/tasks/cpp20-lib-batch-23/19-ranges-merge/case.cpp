#include <algorithm>
#include <cstdio>
#include <functional>
#include <vector>

int main() {
    std::vector<int> a{1, 3, 5};
    std::vector<int> b{2, 3, 6};
    std::vector<int> o(8, 0);
    auto r = std::ranges::merge(a, b, o.begin());
    std::printf("m=");
    for (auto i = o.begin(); i != r.out; ++i) std::printf("%d,", *i);
    std::printf(" n=%ld\n", (long)(r.out - o.begin()));
    std::vector<int> d{5, 3, 1};
    std::vector<int> e{6, 3, 2};
    auto r2 = std::ranges::merge(d, e, o.begin(), std::greater<>{});
    std::printf("desc=");
    for (auto i = o.begin(); i != r2.out; ++i) std::printf("%d,", *i);
    std::printf("\n");
    std::vector<int> empty;
    auto r3 = std::ranges::merge(a, empty, o.begin());
    std::printf("empty=%ld\n", (long)(r3.out - o.begin()));
    std::vector<int> dup{2, 2};
    std::vector<int> dup2{2, 2};
    auto r4 = std::ranges::merge(dup, dup2, o.begin());
    std::printf("dup=");
    for (auto i = o.begin(); i != r4.out; ++i) std::printf("%d,", *i);
    std::printf(" n=%ld\n", (long)(r4.out - o.begin()));
}
