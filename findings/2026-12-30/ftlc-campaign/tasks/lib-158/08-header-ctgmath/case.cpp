#include <ctgmath>
#include <cstdio>
int main() {
    double x = std::sin(0.0);
    printf("%d %d\n", (int)(x == 0.0), (int)(std::cos(0.0) == 1.0));
    return 0;
}
