#include <regex>
#include <string>
#include <cstdio>
int main() {
    std::string s = "abc123";
    std::regex r("([a-z]+)([0-9]+)");
    std::smatch m;
    bool ok = std::regex_match(s, m, r);
    std::printf("ok=%d g1=%s g2=%s\n", (int)ok, ok ? m[1].str().c_str() : "", ok ? m[2].str().c_str() : "");
    return 0;
}
