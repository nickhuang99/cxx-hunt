#include <cmath>
#include <cstdio>
int main() {
    std::printf("neg=%d pos=%d zero=%d\n", (int)std::signbit(-1.0) != 0, (int)std::signbit(1.0) != 0, (int)std::signbit(0.0) != 0);
    return 0;
}
