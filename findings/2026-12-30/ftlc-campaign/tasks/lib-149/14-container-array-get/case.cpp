#include <array>
#include <cstdio>
int main() {
    std::array<int, 3> a = {{10, 20, 30}};
    std::get<1>(a) = 99;
    printf("%d %d %.1f\n", std::get<0>(a), std::get<1>(a), std::get<2>(std::array<double,3>{{1.5,2.5,3.5}}));
    return 0;
}
