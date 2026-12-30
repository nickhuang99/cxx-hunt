#include <algorithm>
#include <cstdio>
#include <vector>

struct S { int k; };

int main() {
    std::vector<int> v{2, 4, 6, 1, 3, 5};
    auto i = std::ranges::partition_point(v, [](int x) { return x % 2 == 0; });
    std::printf("p=%ld val=%d\n", (long)(i - v.begin()), *i);
    std::vector<S> s{{2}, {4}, {1}};
    auto j = std::ranges::partition_point(s, [](int x) { return x % 2 == 0; }, &S::k);
    std::printf("proj=%ld\n", (long)(j - s.begin()));
    std::vector<int> e;
    auto k = std::ranges::partition_point(e, [](int) { return true; });
    std::printf("empty=%ld same=%d\n", (long)(k - e.begin()), (k == e.end()) ? 1 : 0);
    std::vector<int> t{2, 4, 6};
    auto p = std::ranges::partition_point(t, [](int x) { return x % 2 == 0; });
    std::printf("all=%ld\n", (long)(p - t.begin()));
    std::vector<int> z{1, 3};
    auto q = std::ranges::partition_point(z, [](int x) { return x % 2 == 0; });
    std::printf("none=%ld\n", (long)(q - z.begin()));
}
