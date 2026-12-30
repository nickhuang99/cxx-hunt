// std::get_time (C++11, N2071, <iomanip>)
#include <iomanip>
#include <sstream>
#include <ctime>
#include <cstdio>
int main() {
    std::tm t = std::tm();
    std::istringstream is("2021-04-15 10:30:45");
    is >> std::get_time(&t, "%Y-%m-%d %H:%M:%S");
    std::printf("ok fail=%d y=%d mo=%d d=%d h=%d mi=%d s=%d\n", (int)is.fail(),
                t.tm_year + 1900, t.tm_mon + 1, t.tm_mday, t.tm_hour, t.tm_min, t.tm_sec);
    std::tm t2 = std::tm();
    std::istringstream is2("not-a-date");
    is2 >> std::get_time(&t2, "%Y-%m-%d");
    std::printf("bad fail=%d\n", (int)is2.fail());
    std::tm t3 = std::tm();
    std::istringstream is3("15:04:05");
    is3 >> std::get_time(&t3, "%H:%M:%S");
    std::printf("time fail=%d h=%d mi=%d s=%d\n", (int)is3.fail(), t3.tm_hour, t3.tm_min, t3.tm_sec);
    return 0;
}
