#include <cstdio>
#include <regex>
#include <string>
int main() {
    try {
        std::regex re("a+", std::regex::extended);
        std::printf("extended-compiled match=%d\n", (int)std::regex_search(std::string("xaaay"), re));
    } catch (const std::regex_error& e) {
        std::printf("extended threw code=%d\n", (int)e.code());
    }
    return 0;
}
