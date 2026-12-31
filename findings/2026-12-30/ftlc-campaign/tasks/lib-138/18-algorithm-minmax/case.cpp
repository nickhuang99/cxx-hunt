#include <algorithm>
#include <utility>
#include <cstdio>
int main() {
    auto p = std::minmax(3, 7);
    auto q = std::minmax({5, 1, 9, 2});
    std::printf("a=%d b=%d c=%d d=%d\n", p.first, p.second, q.first, q.second);
    return 0;
}
