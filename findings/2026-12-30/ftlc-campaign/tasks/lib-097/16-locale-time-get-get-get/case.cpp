#include <locale>
#include <sstream>
#include <ctime>
#include <cstdio>
#include <iomanip>
int main() {
    std::tm tm = std::tm();
    std::istringstream in("2020 15");
    in.imbue(std::locale::classic());
    in >> std::get_time(&tm, "%Y %d");
    std::printf("fail=%d year=%d mday=%d\n", (int)in.fail(), tm.tm_year, tm.tm_mday);
    return 0;
}
