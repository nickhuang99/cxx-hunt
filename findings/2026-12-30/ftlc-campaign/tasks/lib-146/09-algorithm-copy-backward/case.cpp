#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3, 0, 0};
    std::copy_backward(v.begin(), v.begin() + 2, v.end());
    std::printf("%d%d%d%d%d\n", v[0], v[1], v[2], v[3], v[4]);
    return 0;
}
