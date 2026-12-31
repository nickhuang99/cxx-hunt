#include <numeric>
#include <vector>
#include <functional>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3, 4};
    int s = std::accumulate(v.begin(), v.end(), 0);
    int p = std::accumulate(v.begin(), v.end(), 1, std::multiplies<int>());
    std::printf("s=%d p=%d\n", s, p);
    return 0;
}
