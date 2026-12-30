#include <locale>
#include <sstream>
#include <iterator>
#include <ctime>
#include <cstdio>
int main() {
    std::time_get<char> const& tg = std::use_facet<std::time_get<char>>(std::locale::classic());
    std::istringstream ss("2020 01 02");
    ss.imbue(std::locale::classic());
    std::ios_base::iostate err = std::ios_base::goodbit;
    std::tm tm = std::tm();
    std::istreambuf_iterator<char> it = tg.get_date(ss, std::istreambuf_iterator<char>(), ss, err, &tm);
    (void)it;
    std::printf("err=%d year=%d\n", (int)(err != 0), tm.tm_year);
    return 0;
}
