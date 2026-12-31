#include <format>
#include <string>
#include <cstdio>
int main() {
    std::string s = std::format("{}-{:02d}", "x", 7);
    std::printf("%s len=%d\n", s.c_str(), (int)s.size());
    return 0;
}
