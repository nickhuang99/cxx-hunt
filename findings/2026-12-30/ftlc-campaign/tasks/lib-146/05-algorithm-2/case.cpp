#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3, 2};
    std::printf("c2=%d cnt=%d adj=%d\n", (int)std::count(v.begin(), v.end(), 2),
        (int)std::distance(v.begin(), std::find(v.begin(), v.end(), 3)),
        (int)std::adjacent_find(v.begin(), v.end()).operator->());
    return 0;
}
