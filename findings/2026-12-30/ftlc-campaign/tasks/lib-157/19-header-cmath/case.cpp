#include <cmath>
#include <cstdio>
int main() {
    printf("%d %d %d\n", (int)(std::sqrt(16.0) == 4.0), (int)(std::abs(-3) == 3), (int)(std::floor(1.7) == 1.0));
    return 0;
}
