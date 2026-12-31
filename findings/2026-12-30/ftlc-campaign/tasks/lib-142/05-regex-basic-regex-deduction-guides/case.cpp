#include <regex>
#include <string>
#include <cstdio>
int main() {
    std::basic_regex re(std::string("a+"));
    std::printf("match=%d\n", (int)std::regex_search(std::string("caaab"), re));
    return 0;
}
