// P1072R10: basic_string::resize_and_overwrite
#include <string>
#include <cstdio>

int main() {
    std::string s = "hello";
    s.resize_and_overwrite(8, [](char* p, std::size_t n) -> std::size_t {
        for (std::size_t i = 0; i < n; ++i) p[i] = char('a' + i);
        return 8;
    });
    std::string t = "abcdef";
    t.resize_and_overwrite(4, [](char* p, std::size_t n) -> std::size_t { return n; });
    std::string u = "xyz";
    u.resize_and_overwrite(u.size(), [](char*, std::size_t) -> std::size_t { return 0; });
    std::string v = "12345";
    v.resize_and_overwrite(5, [](char* p, std::size_t n) -> std::size_t { p[n - 1] = 'X'; return n; });
    std::printf("%s %zu | %s %zu | [%s] %zu | %s\n",
                s.c_str(), s.size(), t.c_str(), t.size(), u.c_str(), u.size(), v.c_str());
    return 0;
}
