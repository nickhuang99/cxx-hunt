#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> a{1, 2, 3}, b{3, 1, 2}, c{1, 2, 2};
    std::printf("p=%d np=%d\n", (int)std::is_permutation(a.begin(), a.end(), b.begin()), (int)std::is_permutation(a.begin(), a.end(), c.begin()));
    return 0;
}
