#include <vector>
#include <iterator>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3, 4};
    auto a = v.begin(), b = v.end();
    std::printf("diff=%d idx=%d cmp=%d\n", (int)(b - a), (int)(a[2]), (int)(a < b));
    return 0;
}
