#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{3, 1, 4, 1, 5};
    std::sort(v.begin(), v.end());
    std::printf("s=%d%d%d%d%d\n", v[0], v[1], v[2], v[3], v[4]);
    std::vector<int> u{9, 2, 7};
    std::partial_sort(u.begin(), u.begin() + 1, u.end());
    std::printf("min=%d\n", u[0]);
    return 0;
}
