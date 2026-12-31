#include <sstream>
#include <string_view>
#include <cstdio>
int main() {
    std::stringstream s;
    s << "xy";
    std::string_view v = s.view();
    std::printf("v=%.*s\n", (int)v.size(), v.data());
    return 0;
}
