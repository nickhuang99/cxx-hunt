#include <initializer_list>
#include <iterator>
#include <cstdio>
int main() {
    std::initializer_list<int> il = {1, 2, 3};
    int s = 0;
    for (std::initializer_list<int>::const_iterator it = std::begin(il); it != std::end(il); ++it) s += *it;
    std::printf("s=%d first=%d\n", s, *std::begin(il));
    return 0;
}
