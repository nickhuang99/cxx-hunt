#include <algorithm>
#include <cstdio>
#include <functional>
#include <vector>

struct S { int k; };

int main() {
    std::vector<int> v{1, 3, 3, 5, 7};
    std::printf("b3=%d b4=%d b1=%d b9=%d\n", std::ranges::binary_search(v, 3) ? 1 : 0,
                std::ranges::binary_search(v, 4) ? 1 : 0,
                std::ranges::binary_search(v, 1) ? 1 : 0,
                std::ranges::binary_search(v, 9) ? 1 : 0);
    std::vector<int> d{7, 5, 3, 1};
    std::printf("desc=%d %d\n",
                std::ranges::binary_search(d, 5, std::greater<>{}) ? 1 : 0,
                std::ranges::binary_search(d, 4, std::greater<>{}) ? 1 : 0);
    std::vector<S> s{{1}, {2}, {3}};
    std::printf("proj=%d %d\n",
                std::ranges::binary_search(s, 2, std::less<>{}, &S::k) ? 1 : 0,
                std::ranges::binary_search(s, 4, std::less<>{}, &S::k) ? 1 : 0);
    std::vector<int> e;
    std::printf("empty=%d\n", std::ranges::binary_search(e, 1) ? 1 : 0);
}
