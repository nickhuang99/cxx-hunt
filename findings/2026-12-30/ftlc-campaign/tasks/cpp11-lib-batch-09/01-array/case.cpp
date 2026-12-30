// std::array (C++11, container/array) -- aggregate fixed-size array, no heap
#include <array>
#include <cstdio>
#include <algorithm>
int main() {
    std::array<int,4> a = {4,1,3,2};
    std::array<int,4> b{};                 // value-initialized to zeros
    printf("size=%zu front=%d back=%d b0=%d\n", a.size(), a.front(), a.back(), b[0]);
    a.at(1) = 10; a[2] = 30;
    a.fill(7);
    printf("fill=%d,%d,%d,%d\n", a[0], a[1], a[2], a[3]);
    std::array<int,4> c = {4,1,3,2};
    std::sort(c.begin(), c.end());
    printf("sorted=%d,%d,%d,%d max=%d\n", c[0], c[1], c[2], c[3], c.back());
    std::swap(c, b);
    printf("swap=%d,%d empty=%d\n", c[0], b.back(), (int)(std::array<int,0>{}.size() == 0));
    const std::array<int,4>& cr = b;
    printf("const_at=%d\n", cr.at(3));
    return 0;
}
