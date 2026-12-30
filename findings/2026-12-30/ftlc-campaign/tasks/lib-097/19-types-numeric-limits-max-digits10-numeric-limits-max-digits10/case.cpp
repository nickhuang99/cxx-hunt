#include <limits>
#include <cstdio>
int main() {
    std::printf("max_digits10_double=%d max_digits10_int=%d\n", (int)std::numeric_limits<double>::max_digits10, (int)std::numeric_limits<int>::max_digits10);
    return 0;
}
