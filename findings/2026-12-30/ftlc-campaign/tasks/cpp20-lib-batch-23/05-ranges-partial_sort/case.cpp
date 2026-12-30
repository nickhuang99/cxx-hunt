#include <algorithm>
#include <cstdio>
#include <functional>
#include <vector>

int main() {
    std::vector<int> v{9, 1, 8, 2, 7, 3, 6, 4, 5};
    auto r = std::ranges::partial_sort(v, v.begin() + 4);
    std::printf("p4=");
    for (int i = 0; i < 4; ++i) std::printf("%d,", v[i]);
    std::vector<int> tail(v.begin() + 4, v.end());
    std::sort(tail.begin(), tail.end());
    std::printf(" tail=");
    for (int x : tail) std::printf("%d,", x);
    std::printf(" rend=%d\n", (r == v.end()) ? 1 : 0);
    std::vector<int> w{9, 1, 8, 2, 7, 3, 6, 4, 5};
    std::ranges::partial_sort(w, w.begin() + 3, std::greater<>{});
    std::printf("desc=");
    for (int i = 0; i < 3; ++i) std::printf("%d,", w[i]);
    std::printf("\n");
    std::vector<int> z{3, 1, 2};
    std::ranges::partial_sort(z, z.begin());
    std::printf("z=%d,%d,%d\n", z[0], z[1], z[2]);
    std::vector<int> e;
    auto re = std::ranges::partial_sort(e, e.begin());
    std::printf("empty=%d\n", (re == e.end()) ? 1 : 0);
}
