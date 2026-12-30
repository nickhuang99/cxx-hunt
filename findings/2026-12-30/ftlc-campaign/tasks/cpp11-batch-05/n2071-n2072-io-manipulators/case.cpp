// N2071/N2072 Money, Time, and hexfloat I/O manipulators (C++11):
// std::get_time / std::put_time (N2071) and std::hexfloat / std::defaultfloat (N2072),
// plus put_money / get_money from C++11.
#include <cstdio>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <locale>
int main() {
    std::tm t = std::tm();
    t.tm_year = 121; t.tm_mon = 3; t.tm_mday = 15; t.tm_hour = 10; t.tm_min = 30; t.tm_sec = 45;
    std::ostringstream os;
    os << std::put_time(&t, "%Y-%m-%d %H:%M:%S");
    std::printf("put_time=%s\n", os.str().c_str());
    std::tm t2 = std::tm();
    std::istringstream is("2021-04-15 10:30:45");
    is >> std::get_time(&t2, "%Y-%m-%d %H:%M:%S");
    std::printf("get_time fail=%d y=%d mo=%d d=%d h=%d mi=%d s=%d\n", (int)is.fail(),
                t2.tm_year + 1900, t2.tm_mon + 1, t2.tm_mday, t2.tm_hour, t2.tm_min, t2.tm_sec);
    std::ostringstream hf;
    hf << std::hexfloat << 0.5;
    std::printf("hexfloat=%s\n", hf.str().c_str());
    std::ostringstream df;
    df << std::hexfloat << 0.5 << std::defaultfloat << ' ' << 1.5;
    std::printf("defaultfloat=%s\n", df.str().c_str());
    std::ostringstream mo;
    mo.imbue(std::locale::classic());
    mo << std::put_money(12345) << ' ' << std::put_money(12345.67);
    std::printf("put_money=%s\n", mo.str().c_str());
    return 0;
}
