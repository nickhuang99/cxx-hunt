#include <tuple>
#include <cstdio>
int main() {
    std::tuple<int, int> a{1, 2}, b{1, 3};
    std::printf("lt=%d eq=%d ge=%d\n", (int)(a < b), (int)(a == a), (int)(b >= a));
    return 0;
}
