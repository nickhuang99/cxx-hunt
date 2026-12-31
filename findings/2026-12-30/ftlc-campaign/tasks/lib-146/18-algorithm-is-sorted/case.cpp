#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> a{1, 2, 2}, b{2, 1};
    std::printf("a=%d b=%d gt=%d\n", (int)std::is_sorted(a.begin(), a.end()), (int)std::is_sorted(b.begin(), b.end()),
        (int)std::is_sorted(b.begin(), b.end(), std::greater<int>()));
    return 0;
}
