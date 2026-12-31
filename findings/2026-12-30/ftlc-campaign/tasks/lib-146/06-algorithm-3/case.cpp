#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3};
    std::transform(v.begin(), v.end(), v.begin(), [](int x){ return x * 10; });
    std::fill(v.begin() + 1, v.end(), 0);
    std::printf("%d %d %d\n", v[0], v[1], v[2]);
    return 0;
}
