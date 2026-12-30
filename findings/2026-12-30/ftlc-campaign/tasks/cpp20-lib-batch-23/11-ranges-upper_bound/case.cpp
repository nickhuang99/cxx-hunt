#include <algorithm>
#include <cstdio>
#include <functional>
#include <vector>

int main() {
    std::vector<int> v{1, 3, 3, 5, 7};
    std::printf("ub3=%ld\n", (long)(std::ranges::upper_bound(v, 3) - v.begin()));
    std::printf("ub4=%ld\n", (long)(std::ranges::upper_bound(v, 4) - v.begin()));
    auto k = std::ranges::upper_bound(v, 0);
    std::printf("ub0=%ld\n", (long)(k - v.begin()));
    auto z = std::ranges::upper_bound(v, 9);
    std::printf("ub9=%ld end=%d\n", (long)(z - v.begin()), (z == v.end()) ? 1 : 0);
    std::vector<int> d{7, 5, 3, 3, 1};
    std::printf("desc=%ld\n",
                (long)(std::ranges::upper_bound(d, 3, std::greater<>{}) - d.begin()));
    std::vector<int> e;
    auto q = std::ranges::upper_bound(e, 5);
    std::printf("empty=%ld same=%d\n", (long)(q - e.begin()), (q == e.end()) ? 1 : 0);
    std::vector<int> dup{4, 4, 4};
    std::printf("dup=%ld\n", (long)(std::ranges::upper_bound(dup, 4) - dup.begin()));
}
