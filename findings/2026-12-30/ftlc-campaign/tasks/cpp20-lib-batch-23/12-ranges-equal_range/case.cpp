#include <algorithm>
#include <cstdio>
#include <functional>
#include <vector>

struct S { int k; };

int main() {
    std::vector<int> v{1, 3, 3, 5, 7};
    auto r = std::ranges::equal_range(v, 3);
    std::printf("er3=%ld..%ld\n", (long)(r.begin() - v.begin()), (long)(r.end() - v.begin()));
    auto r2 = std::ranges::equal_range(v, 4);
    std::printf("er4=%ld..%ld empty=%d\n", (long)(r2.begin() - v.begin()),
                (long)(r2.end() - v.begin()),
                r2.begin() == r2.end() ? 1 : 0);
    std::vector<int> d{7, 5, 3, 3, 1};
    auto r3 = std::ranges::equal_range(d, 3, std::greater<>{});
    std::printf("desc=%ld..%ld\n", (long)(r3.begin() - d.begin()),
                (long)(r3.end() - d.begin()));
    std::vector<S> s{{1}, {2}, {2}, {3}};
    auto r4 = std::ranges::equal_range(s, 2, std::less<>{}, &S::k);
    std::printf("proj=%ld..%ld\n", (long)(r4.begin() - s.begin()),
                (long)(r4.end() - s.begin()));
    std::vector<int> e;
    auto r5 = std::ranges::equal_range(e, 5);
    std::printf("empty=%ld..%ld\n", (long)(r5.begin() - e.begin()),
                (long)(r5.end() - e.begin()));
}
