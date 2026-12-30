// probe: hypot(inf) / hypot(nan) / huge values — documents libstdc++ vs ftlc divergence
#include <cmath>
#include <cstdio>
int main() {
    double inf = std::hypot(1.0, INFINITY, 2.0);
    double nanv = std::hypot(1.0, std::nan(""), 2.0);
    double big = std::hypot(1e300, 1e300, 1e300);
    std::printf("inf=%g inf_gt=%d nan_isnan=%d big=%.6g\n",
                inf, (int)(inf > 1e308), (int)std::isnan(nanv), big);
    return 0;
}
