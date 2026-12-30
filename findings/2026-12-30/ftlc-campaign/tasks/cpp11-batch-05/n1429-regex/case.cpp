// N1429 Regular expressions library (C++11): std::regex over ECMAScript grammar.
#include <cstdio>
#include <regex>
#include <string>
int main() {
    std::regex re("[a-z]+(\\d+)");
    std::string s = "abc123 def456";
    std::smatch m;
    if (std::regex_search(s, m, re)) {
        std::printf("match=%s sub1=%s pos=%d\n", m[0].str().c_str(), m[1].str().c_str(), (int)m.position());
    }
    if (std::regex_match(s, re)) std::printf("full\n"); else std::printf("no-full\n");
    std::string rep = std::regex_replace(s, std::regex("(\\d+)"), "[$1]");
    std::printf("rep=%s\n", rep.c_str());
    int count = 0;
    for (std::sregex_iterator it(s.begin(), s.end(), re), end; it != end; ++it) ++count;
    std::printf("count=%d\n", count);
    try {
        std::regex bad("([a-z]");
        std::printf("bad-accepted\n");
    } catch (const std::regex_error& e) {
        std::printf("regex_error code=%d\n", (int)e.code());
    }
    std::printf("icase=%d\n", (int)std::regex_search(std::string("ABC"), std::regex("abc", std::regex::icase)));
    return 0;
}
