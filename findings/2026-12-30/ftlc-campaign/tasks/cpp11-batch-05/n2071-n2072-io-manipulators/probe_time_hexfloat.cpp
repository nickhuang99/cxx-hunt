// probe: the N2071 part (get_time/put_time) and N2072 part (hexfloat/defaultfloat) only, without money facets
#include <cstdio>
#include <ctime>
#include <iomanip>
#include <sstream>
int main() {
    std::tm t = std::tm();
    t.tm_year = 121; t.tm_mon = 3; t.tm_mday = 15; t.tm_hour = 10; t.tm_min = 30; t.tm_sec = 45;
    std::ostringstream os; os << std::put_time(&t, "%Y-%m-%d %H:%M:%S");
    std::tm t2 = std::tm(); std::istringstream is("2021-04-15 10:30:45");
    is >> std::get_time(&t2, "%Y-%m-%d %H:%M:%S");
    std::ostringstream hf; hf << std::hexfloat << 0.5;
    std::printf("put_time=%s\nget_time fail=%d y=%d mo=%d d=%d h=%d mi=%d s=%d\nhexfloat=%s\n",
        os.str().c_str(), (int)is.fail(), t2.tm_year + 1900, t2.tm_mon + 1, t2.tm_mday, t2.tm_hour, t2.tm_min, t2.tm_sec, hf.str().c_str());
    return 0;
}
