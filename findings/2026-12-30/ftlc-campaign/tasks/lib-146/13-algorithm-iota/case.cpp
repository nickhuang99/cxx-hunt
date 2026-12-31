#include <numeric>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v(4);
    std::iota(v.begin(), v.end(), 10);
    std::printf("%d %d %d %d\n", v[0], v[1], v[2], v[3]);
    return 0;
}
