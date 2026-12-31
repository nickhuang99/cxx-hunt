#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{5, 2, 8, 1, 9};
    std::sort(v.begin(), v.end());
    std::printf("s=%d%d%d%d%d\n", v[0], v[1], v[2], v[3], v[4]);
    std::nth_element(v.begin(), v.begin() + 2, v.end());
    std::printf("nth=%d\n", v[2]);
    return 0;
}
