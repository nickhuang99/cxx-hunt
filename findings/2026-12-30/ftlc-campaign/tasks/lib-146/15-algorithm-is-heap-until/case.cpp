#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{9, 5, 7, 8, 1};
    auto it = std::is_heap_until(v.begin(), v.end());
    std::printf("until=%d\n", (int)(it - v.begin()));
    return 0;
}
