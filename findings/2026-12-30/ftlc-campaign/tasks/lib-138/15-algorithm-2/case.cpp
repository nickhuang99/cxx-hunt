#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 3, 3, 5, 7};
    std::printf("bs=%d lb=%d ub=%d\n",
        (int)std::binary_search(v.begin(), v.end(), 3),
        (int)(std::lower_bound(v.begin(), v.end(), 3) - v.begin()),
        (int)(std::upper_bound(v.begin(), v.end(), 3) - v.begin()));
    return 0;
}
