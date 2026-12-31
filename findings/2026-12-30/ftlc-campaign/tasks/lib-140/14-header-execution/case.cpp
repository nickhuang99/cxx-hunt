#include <execution>
#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{3, 1, 2};
    std::sort(std::execution::seq, v.begin(), v.end());
    std::printf("seq=%d%d%d\n", v[0], v[1], v[2]);
    std::printf("is_exec=%d\n", (int)std::is_execution_policy<std::execution::sequenced_policy>::value);
    return 0;
}
