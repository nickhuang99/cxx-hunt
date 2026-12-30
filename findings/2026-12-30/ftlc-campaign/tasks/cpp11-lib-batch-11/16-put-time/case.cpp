// std::put_time (C++11, N2071, <iomanip>)
#include <iomanip>
#include <sstream>
#include <ctime>
#include <cstdio>
int main() {
    std::tm t = std::tm();
    t.tm_year = 121; t.tm_mon = 3; t.tm_mday = 15;
    t.tm_hour = 10; t.tm_min = 30; t.tm_sec = 45;
    t.tm_wday = 4; t.tm_yday = 104;
    std::ostringstream os;
    os << std::put_time(&t, "%Y-%m-%d %H:%M:%S") << '\n'
       << std::put_time(&t, "%H:%M") << '\n'
       << std::put_time(&t, "%j %w") << '\n'
       << std::put_time(&t, "100%%");
    std::printf("put_time=[%s]\n", os.str().c_str());
    return 0;
}
