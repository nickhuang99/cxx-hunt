#include <algorithm>
#include <cstdio>
#include <functional>
#include <vector>

struct S { int k; };

int main() {
    std::vector<int> v{1, 3, 3, 5, 7};
    auto i = std::ranges::lower_bound(v, 3);
    std::printf("lb3=%ld\n", (long)(i - v.begin()));
    auto j = std::ranges::lower_bound(v, 4);
    std::printf("lb4=%ld\n", (long)(j - v.begin()));
    auto k = std::ranges::lower_bound(v, 9);
    std::printf("lb9=%ld end=%d\n", (long)(k - v.begin()), (k == v.end()) ? 1 : 0);
    std::vector<int> d{7, 5, 3, 3, 1};
    auto c = std::ranges::lower_bound(d, 3, std::greater<>{});
    std::printf("desc=%ld\n", (long)(c - d.begin()));
    std::vector<int> e;
    auto q = std::ranges::lower_bound(e, 5);
    std::printf("empty=%ld same=%d\n", (long)(q - e.begin()), (q == e.end()) ? 1 : 0);
    std::vector<S> s{{1}, {2}, {2}, {3}};
    auto p = std::ranges::lower_bound(s, 2, std::less<>{}, &S::k);
    std::printf("proj=%ld\n", (long)(p - s.begin()));
    std::vector<int> one{5};
    std::printf("one5=%ld one4=%ld\n",
                (long)(std::ranges::lower_bound(one, 5) - one.begin()),
                (long)(std::ranges::lower_bound(one, 4) - one.begin()));
}
