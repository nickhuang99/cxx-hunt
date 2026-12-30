#include <algorithm>
#include <cstdio>
#include <vector>

struct S { int k; char id; };

int main() {
    std::vector<S> s{{3, 'a'}, {1, 'b'}, {2, 'c'}, {4, 'd'}, {1, 'e'}};
    auto r = std::ranges::stable_partition(s, [](int x) { return x <= 2; }, &S::k);
    std::printf("idx=%ld order=", (long)(r.begin() - s.begin()));
    for (auto& e : s) std::printf("%c%d,", e.id, e.k);
    std::printf(" endok=%d\n", (r.end() == s.end()) ? 1 : 0);
    std::vector<int> v{1, 2, 3, 4, 5, 6, 7, 8};
    auto r2 = std::ranges::stable_partition(v.begin(), v.end(),
                                            [](int x) { return x % 2 == 1; });
    std::printf("odd=");
    for (int x : v) std::printf("%d,", x);
    std::printf(" p=%ld\n", (long)(r2.begin() - v.begin()));
    std::vector<int> e;
    auto r3 = std::ranges::stable_partition(e, [](int) { return true; });
    std::printf("empty=%ld same=%d\n", (long)(r3.begin() - e.begin()),
                (r3.begin() == r3.end()) ? 1 : 0);
}
