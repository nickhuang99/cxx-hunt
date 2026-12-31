#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> a{1, 2}, b{1, 2}, c{1, 3};
    std::printf("eq=%d ne=%d range=%d\n", (int)std::equal(a.begin(), a.end(), b.begin()),
        (int)std::equal(a.begin(), a.end(), c.begin()),
        (int)std::equal(a.begin(), a.end(), b.begin(), b.end()));
    return 0;
}
