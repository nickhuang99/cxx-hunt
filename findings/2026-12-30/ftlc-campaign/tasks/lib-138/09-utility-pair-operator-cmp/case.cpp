#include <utility>
#include <cstdio>
int main() {
    std::pair<int, int> a{1, 2}, b{1, 3}, c{1, 2};
    std::printf("lt=%d eq=%d ge=%d le=%d\n",
        (int)(a < b), (int)(a == c), (int)(b >= a), (int)(a <= c));
    return 0;
}
