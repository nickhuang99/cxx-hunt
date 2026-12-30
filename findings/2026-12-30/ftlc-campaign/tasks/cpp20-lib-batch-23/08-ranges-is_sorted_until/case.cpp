#include <algorithm>
#include <cstdio>
#include <functional>
#include <vector>

int main() {
    std::vector<int> a{1, 2, 3, 2, 1};
    auto i = std::ranges::is_sorted_until(a);
    std::printf("a=%ld val=%d\n", (long)(i - a.begin()), *i);
    std::vector<int> s{1, 2, 3};
    auto j = std::ranges::is_sorted_until(s);
    std::printf("sorted=%ld end=%d\n", (long)(j - s.begin()),
                (j == s.end()) ? 1 : 0);
    std::vector<int> d{5, 3, 4};
    auto k = std::ranges::is_sorted_until(d, std::greater<>{});
    std::printf("desc=%ld val=%d\n", (long)(k - d.begin()), *k);
    std::vector<int> e;
    auto q = std::ranges::is_sorted_until(e);
    std::printf("empty=%ld same=%d\n", (long)(q - e.begin()), (q == e.end()) ? 1 : 0);
    std::vector<int> z{2, 1};
    std::printf("first=%ld\n", (long)(std::ranges::is_sorted_until(z) - z.begin()));
}
