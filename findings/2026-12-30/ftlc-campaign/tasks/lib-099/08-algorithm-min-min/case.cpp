#include <algorithm>
#include <cstdio>
int main() {
    std::printf("min=%d pair=%d\n", std::min(3, 5), (int)std::min(std::make_pair(1, 2), std::make_pair(1, 3)).second);
    return 0;
}
