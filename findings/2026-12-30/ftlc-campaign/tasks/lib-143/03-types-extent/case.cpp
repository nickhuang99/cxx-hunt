#include <type_traits>
#include <cstdio>
int main() {
    std::printf("a=%d b=%d c=%d\n", (int)std::extent<int[3]>::value, (int)std::extent<int[]>::value, (int)std::extent<int[2][4], 1>::value);
    return 0;
}
