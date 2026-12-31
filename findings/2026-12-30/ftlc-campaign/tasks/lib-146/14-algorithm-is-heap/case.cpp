#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> h{3, 1, 2}, nh{1, 3, 2};
    std::printf("h=%d nh=%d\n", (int)std::is_heap(h.begin(), h.end()), (int)std::is_heap(nh.begin(), nh.end()));
    return 0;
}
