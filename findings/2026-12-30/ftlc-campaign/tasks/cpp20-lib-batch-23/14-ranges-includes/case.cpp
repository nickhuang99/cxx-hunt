#include <algorithm>
#include <cstdio>
#include <functional>
#include <vector>

int main() {
    std::vector<int> a{1, 2, 3, 4, 5, 6};
    std::vector<int> b{2, 4, 6};
    std::vector<int> c{2, 4, 7};
    std::printf("inc=%d %d\n", std::ranges::includes(a, b) ? 1 : 0,
                std::ranges::includes(a, c) ? 1 : 0);
    std::vector<int> e;
    std::printf("empty=%d %d\n", std::ranges::includes(e, e) ? 1 : 0,
                std::ranges::includes(a, e) ? 1 : 0);
    std::printf("into_empty=%d\n", std::ranges::includes(e, a) ? 1 : 0);
    std::vector<int> d{6, 4, 2};
    std::vector<int> f{6, 4};
    std::printf("desc=%d %d\n",
                std::ranges::includes(d, f, std::greater<>{}) ? 1 : 0,
                std::ranges::includes(f, d, std::greater<>{}) ? 1 : 0);
    std::vector<int> same{3, 5};
    std::printf("same=%d\n", std::ranges::includes(same, same) ? 1 : 0);
}
