#include <tuple>
#include <string>
#include <cstdio>
int main() {
    std::tuple<int, std::string, double> t(1, "two", 0.5);
    std::get<0>(t) = 10;
    std::string s = std::get<1>(t);
    int a = 0, b = 0;
    std::tie(a, b) = std::make_tuple(4, 5);
    std::printf("i=%d s=%s a=%d b=%d dd=%.1f\n", std::get<0>(t), s.c_str(), a, b, std::get<2>(t));
    return 0;
}
