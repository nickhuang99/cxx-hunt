#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 3, 2, 4};
    auto it = std::is_sorted_until(v.begin(), v.end());
    std::printf("until=%d\n", (int)(it - v.begin()));
    return 0;
}
