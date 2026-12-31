#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> a{1, 2, 3}, b(3);
    std::copy(a.begin(), a.end(), b.begin());
    std::printf("%d%d%d ret_ok=%d\n", b[0], b[1], b[2], (int)(std::copy(a.begin(), a.end(), b.begin()) == b.end()));
    return 0;
}
