#include <cmath>
#include <cstdio>
int main() {
    int e = 0; double m = std::frexp(8.0, &e); std::printf("m=%.12f e=%d\n", m, e);
    return 0;
}
