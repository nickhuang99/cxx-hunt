// std::get<T>(tuple) is C++14 (N3421); under -std=c++11 gcc/clang reject, ftlc accepts
#include <tuple>
#include <cstdio>
int main() {
    std::tuple<int, double> t(1, 2.5);
    double d = std::get<double>(t);
    std::printf("%.1f\n", d);
    return 0;
}
