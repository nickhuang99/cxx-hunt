#include <functional>
#include <vector>
#include <algorithm>
#include <cstdio>
int main() {
    std::vector<bool> v{true, false, true};
    int c = std::count_if(v.begin(), v.end(), std::logical_not<void>());
    std::printf("c=%d\n", c);
    return 0;
}
