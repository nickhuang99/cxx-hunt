// P1989R2 Range constructor for std::basic_string_view
#include <string_view>
#include <string>
#include <vector>
#include <cstdio>
#include <cctype>
static bool is_space(char c) { return c == ' '; }
static char lower(char c) { return (char)std::tolower((unsigned char)c); }
int main() {
    std::string src = "  Hello World  ";
    std::string_view v(src.begin(), src.end());
    std::printf("[%s] %d\n", v.data(), (int)v.size());
    std::string t = "AbC";
    std::string_view tv(t);
    std::printf("%c %d\n", tv[0], (int)tv.size());
    // contiguous range (string) converts directly
    std::string_view tv2(t);
    (void)tv2;
}
