// std::put_money (C++11, N2071, <iomanip>)
#include <iomanip>
#include <sstream>
#include <locale>
#include <cstdio>
int main() {
    std::ostringstream os;
    os.imbue(std::locale::classic());
    os << std::put_money(12345) << ' ' << std::put_money(12345.67) << ' ' << std::put_money("99", true);
    std::printf("put_money=[%s]\n", os.str().c_str());
    return 0;
}
