#include <utility>
#include <cstdio>
int main() {
    std::pair<int, int> a(1, 2), b(3, 4);
    std::swap(a, b);
    std::printf("a=%d,%d b=%d,%d\n", a.first, a.second, b.first, b.second);
    return 0;
}
