#include <regex>
#include <cstdio>
int main() {
    std::regex a("x+"), b("y+");
    std::swap(a, b);
    std::printf("a_y=%d b_x=%d\n", (int)std::regex_match(std::string("yy"), a), (int)std::regex_match(std::string("xx"), b));
    return 0;
}
