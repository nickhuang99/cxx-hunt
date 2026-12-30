// std::get_money (C++11, N2071, <iomanip>)
#include <iomanip>
#include <sstream>
#include <locale>
#include <cstdio>
int main() {
    long double d = 0;
    std::istringstream is("12345");
    is.imbue(std::locale::classic());
    is >> std::get_money(d);
    std::printf("get_money_ld=%.0Lf fail=%d\n", d, (int)is.fail());
    std::string s;
    std::istringstream is2("123.45");
    is2.imbue(std::locale::classic());
    is2 >> std::get_money(s, true);
    std::printf("get_money_str=[%s] fail=%d\n", s.c_str(), (int)is2.fail());
    return 0;
}
