// floor / floorf / floorl (C++11 <cmath>), cppreference numeric/math/floor
#include <cmath>
#include <cstdio>
#include <limits>
int main() {
    std::printf("floor=%d %d %d %d\n", std::floor(1.9) == 1.0, std::floor(2.0) == 2.0,
                std::floor(-1.2) == -2.0, std::floor(-2.0) == -2.0);
    std::printf("neg-zero=%d %d\n", std::floor(-0.5) == -1.0, std::signbit(std::floor(-0.0)) != 0);
    std::printf("float-long=%d %d\n", std::floorf(2.9f) == 2.0f, std::floorl(-2.1L) == -3.0L);
    double inf = std::numeric_limits<double>::infinity();
    std::printf("inf=%d -inf=%d nan=%d\n", std::floor(inf) == inf, std::floor(-inf) == -inf, std::isnan(std::floor(std::nan(""))));
    std::printf("large=%d\n", std::floor(1e15 + 0.5) == 1e15);
    std::printf("idempotent=%d\n", std::floor(std::floor(7.7)) == std::floor(7.7));
    // relation: floor(x) <= x < floor(x)+1 for sample values
    double xs[] = {-3.7, -0.5, 0.0, 0.5, 3.999, 1e10 + 0.25};
    int ok = 1; for (int i = 0; i < 6; ++i) { double f = std::floor(xs[i]); if (!(f <= xs[i] && xs[i] < f + 1.0)) ok = 0; }
    std::printf("inequality-ok=%d\n", ok);
    return 0;
}
