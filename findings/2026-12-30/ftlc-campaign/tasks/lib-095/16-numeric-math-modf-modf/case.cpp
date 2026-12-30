#include <cmath>
#include <cstdio>
int main() {
    double ip = 0;
    double fp = std::modf(3.25, &ip);
    std::printf("ip=%.1f fp=%.2f\n", ip, fp);
    return 0;
}
