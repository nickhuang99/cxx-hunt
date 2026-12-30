#include <algorithm>
#include <cstdio>
#include <functional>
#include <vector>

int main() {
    std::vector<int> v{1, 4, 2, 5, 3, 6};
    auto r = std::ranges::inplace_merge(v, v.begin() + 3);
    std::printf("m=");
    for (int x : v) std::printf("%d,", x);
    std::printf(" rend=%d\n", (r == v.end()) ? 1 : 0);
    std::vector<int> d{5, 3, 1, 6, 4, 2};
    std::ranges::inplace_merge(d, d.begin() + 3, std::greater<>{});
    std::printf("desc=");
    for (int x : d) std::printf("%d,", x);
    std::printf("\n");
    std::vector<int> one{7};
    std::ranges::inplace_merge(one, one.begin());
    std::printf("one=%d\n", one[0]);
    std::vector<int> s{1, 2, 3};
    std::ranges::inplace_merge(s, s.begin());
    std::ranges::inplace_merge(s, s.end());
    std::printf("edge=");
    for (int x : s) std::printf("%d,", x);
    std::printf("\n");
    std::vector<int> e;
    auto re = std::ranges::inplace_merge(e, e.begin());
    std::printf("empty=%d\n", (re == e.end()) ? 1 : 0);
}
