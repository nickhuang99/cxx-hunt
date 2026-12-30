#include <tuple>
#include <utility>
#include <string>
#include <type_traits>
#include <cstdio>

int main() {
    std::tuple<int, double, std::string> t(1, 2.5, std::string("hi"));
    std::get<int>(t) = 7;               // get<T> yields a mutable reference
    static_assert(std::is_same<decltype(std::get<int>(t)), int&>::value, "get<int> returns int&");
    static_assert(std::is_same<decltype(std::get<1>(t)), double&>::value, "index form still works");

    std::pair<std::string, int> p("abc", 3);
    std::get<std::string>(p) += "!";
    std::get<int>(p) += 4;

    std::tuple<int, double> ct2(3, 4.5);
    const std::tuple<int, double>& ct = ct2;
    const double& d = std::get<double>(ct);

    // tuple with the same type twice: get<int> is valid, get<double> is not;
    // tuple with a const-qualified element type (cppreference example)
    std::tuple<int, const int, double, double> y(1, 2, 6.9, 9.6);
    const int& i1 = std::get<int>(y);
    const int& i2 = std::get<const int>(y);

    // rvalue overload moves the member out
    std::tuple<int, std::string> mv(9, std::string("moved-payload"));
    std::string pulled = std::get<std::string>(std::move(mv));

    std::printf("t0=%d t_byT=%d tdbl=%.1f tstr=%s p=%s,%d d=%.1f y=%d,%d pulled=%s mvempty=%d\n",
                std::get<0>(t), std::get<int>(t), std::get<double>(t), std::get<2>(t).c_str(),
                std::get<std::string>(p).c_str(), std::get<int>(p), d,
                i1, i2, pulled.c_str(), int(std::get<1>(mv).empty()));
    return 0;
}
