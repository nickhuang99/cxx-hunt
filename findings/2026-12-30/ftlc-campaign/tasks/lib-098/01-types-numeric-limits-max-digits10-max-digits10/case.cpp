#include <limits>
#include <cstdio>
int main() {
    std::printf("double=%d float=%d int=%d\n", (int)std::numeric_limits<double>::max_digits10, (int)std::numeric_limits<float>::max_digits10, (int)std::numeric_limits<int>::max_digits10);
    return 0;
}
