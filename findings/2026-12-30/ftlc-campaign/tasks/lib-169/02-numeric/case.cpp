#include <numeric>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v(4);
    std::iota(v.begin(), v.end(), 1);
    int s = std::accumulate(v.begin(), v.end(), 0);
    int ip = std::inner_product(v.begin(), v.end(), v.begin(), 0);
    std::printf("s=%d ip=%d\n", s, ip);
    return 0;
}
