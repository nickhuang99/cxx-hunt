#include <utility>
#include <cstdio>
int main() {
    std::pair<int, int> p = std::make_pair(1, 2);
    int x = 3, y = 4;
    std::swap(x, y);
    std::printf("p=%d,%d x=%d y=%d\n", p.first, p.second, x, y);
    return 0;
}
