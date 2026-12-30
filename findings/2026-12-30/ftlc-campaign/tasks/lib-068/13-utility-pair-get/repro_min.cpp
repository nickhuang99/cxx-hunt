// std::get<T>(pair) is C++14 (N3421); under -std=c++11 gcc/clang reject, ftlc accepts
#include <utility>
#include <cstdio>
int main() {
    std::pair<int, double> p(1, 2.5);
    double d = std::get<double>(p);
    std::printf("%.1f\n", d);
    return 0;
}
