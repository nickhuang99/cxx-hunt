#include <locale>
#include <sstream>
#include <ctime>
#include <cstdio>
int main() {
    std::locale cl = std::locale::classic();
    const std::time_get<char>& tg = std::use_facet<std::time_get<char> >(cl);
    std::istringstream is("2026-12-31");
    std::ios::iostate err = std::ios::goodbit;
    std::tm t; t.tm_year = -1; t.tm_mon = -1; t.tm_mday = -1;
    std::istreambuf_iterator<char> it(is), end;
    tg.get_date(it, end, is, err, &t);
    std::printf("y=%d m=%d d=%d err=%d\n", t.tm_year, t.tm_mon, t.tm_mday, (int)err);
    return 0;
}
