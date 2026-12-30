#include <algorithm>
#include <cstdio>
#include <functional>
#include <vector>

struct S { int k; char c; };

int main() {
    std::vector<S> s{{2, 'a'}, {1, 'b'}, {2, 'c'}, {1, 'd'}, {3, 'e'}};
    std::ranges::stable_sort(s, std::less<>{}, &S::k);
    std::printf("s=");
    for (auto& e : s) std::printf("%c%d,", e.c, e.k);
    std::printf("\n");
    std::vector<int> v{5, 1, 4, 2, 3};
    std::ranges::stable_sort(v, std::greater<>{});
    std::printf("desc=");
    for (int x : v) std::printf("%d,", x);
    std::printf("\n");
    std::vector<int> e;
    std::ranges::stable_sort(e);
    std::vector<int> one{7};
    std::ranges::stable_sort(one);
    std::printf("edge=%d one=%d\n", (int)e.size(), one[0]);
}
