#include <cmath>
#include <cstdio>
int main() {
    double a = std::nextafter(1.0, 2.0), b = std::nextafter(1.0, 0.0);
    double c = std::nextafter(0.0, 1.0);
    std::printf("gt1=%d lt1=%d tiny_pos=%d\n", (int)(a > 1.0 && a < 1.1), (int)(b < 1.0 && b > 0.9), (int)(c > 0.0));
    return 0;
}
