#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> a{5, 6, 7}, b(2, 0);
    std::copy_n(a.begin(), 2, b.begin());
    std::printf("%d %d\n", b[0], b[1]);
    return 0;
}
