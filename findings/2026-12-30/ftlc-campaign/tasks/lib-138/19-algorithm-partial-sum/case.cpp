#include <numeric>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3, 4}, o(v.size());
    std::partial_sum(v.begin(), v.end(), o.begin());
    std::printf("%d %d %d %d\n", o[0], o[1], o[2], o[3]);
    return 0;
}
