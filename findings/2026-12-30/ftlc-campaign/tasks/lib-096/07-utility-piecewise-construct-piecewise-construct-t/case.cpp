#include <utility>
#include <tuple>
#include <cstdio>
int main() {
    std::pair<int, double> p(std::piecewise_construct, std::forward_as_tuple(3), std::forward_as_tuple(2.5));
    std::printf("first=%d second=%.1f tt=%d\n", p.first, p.second, (int)std::is_same<std::piecewise_construct_t, decltype(std::piecewise_construct)>::value);
    return 0;
}
