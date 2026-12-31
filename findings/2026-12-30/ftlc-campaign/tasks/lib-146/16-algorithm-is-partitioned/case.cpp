#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> a{1, 3, 2, 4}, b{2, 4, 1, 3};
    auto odd = [](int x){ return x % 2 == 1; };
    std::printf("a=%d b=%d\n", (int)std::is_partitioned(a.begin(), a.end(), odd), (int)std::is_partitioned(b.begin(), b.end(), odd));
    return 0;
}
