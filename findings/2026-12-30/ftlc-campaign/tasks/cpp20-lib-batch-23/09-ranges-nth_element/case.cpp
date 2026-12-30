#include <algorithm>
#include <cstdio>
#include <functional>
#include <vector>

int main() {
    std::vector<int> v{9, 1, 8, 2, 7, 3, 6, 4, 5};
    auto r = std::ranges::nth_element(v, v.begin() + 4);
    std::printf("nth=%d pos=%ld rend=%d\n", v[4], (long)(r - v.begin()),
                (r == v.end()) ? 1 : 0);
    std::sort(v.begin(), v.begin() + 4);
    std::sort(v.begin() + 5, v.end());
    std::printf("v=");
    for (int x : v) std::printf("%d,", x);
    std::printf("\n");
    std::vector<int> w{9, 1, 8, 2, 7, 3};
    std::ranges::nth_element(w, w.begin() + 2, std::greater<>{});
    std::sort(w.begin(), w.begin() + 2, std::greater<>{});
    std::sort(w.begin() + 3, w.end(), std::greater<>{});
    std::printf("desc=%d,%d |%d| ", w[0], w[1], w[2]);
    for (int i = 3; i < 6; ++i) std::printf(",%d", w[i]);
    std::printf("\n");
    std::vector<int> e;
    auto re = std::ranges::nth_element(e, e.begin());
    std::printf("empty=%d\n", (re == e.end()) ? 1 : 0);
}
