#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3};
    std::for_each(v.begin(), v.end(), [](int& x){ x *= 2; });
    struct Acc { int n = 0; void operator()(int) { ++n; } };
    Acc acc = std::for_each(v.begin(), v.end(), Acc{});
    std::printf("%d%d%d n=%d\n", v[0], v[1], v[2], acc.n);
    return 0;
}
