#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 3, 5, 8};
    auto i1 = std::find(v.begin(), v.end(), 5);
    auto i2 = std::find_if(v.begin(), v.end(), [](int x){ return x > 4; });
    auto i3 = std::find_if_not(v.begin(), v.end(), [](int x){ return x % 2 == 1; });
    std::printf("%d %d %d\n", (int)(i1 - v.begin()), (int)(i2 - v.begin()), (int)(i3 - v.begin()));
    return 0;
}
