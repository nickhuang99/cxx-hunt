#include <sstream>
#include <string>
#include <string_view>
#include <cstdio>
int main() {
    std::istringstream s("abc");
    std::string_view v = s.view();
    std::printf("v=%s\n", std::string(v.data(), v.size()).c_str());
    return 0;
}
