#include <limits>
#include <cstdio>
int main() {
    std::printf("double=%d float=%d\n", (int)std::numeric_limits<double>::digits10, (int)std::numeric_limits<float>::digits10);
    return 0;
}
