#include <cmath>
#include <cstdio>
int main() {
    double ip = 0; double fp = std::modf(2.75, &ip); std::printf("ip=%.12f fp=%.12f\n", ip, fp);
    return 0;
}
