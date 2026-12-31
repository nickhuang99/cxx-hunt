#include <functional>
#include <vector>
#include <numeric>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 4};
    int r = std::accumulate(v.begin(), v.end(), 0, std::bit_or<int>());
    std::printf("%d\n", r);
    return 0;
}
