// N3921 / P0220R1 / P0254R2 / P0403R1 — std::string_view (C++17)
#include <string_view>
#include <string>
#include <cstdio>

int main() {
    std::string s = "hello world";
    std::string_view sv(s);
    std::printf("%zu\n", sv.size());
    sv.remove_prefix(6);
    sv.remove_suffix(1);
    std::printf("%.*s %zu\n", (int)sv.size(), sv.data(), sv.size());   // "worl" 4
    std::printf("%zu %zu\n", sv.find("rl"), sv.find("zz"));            // 1, npos
    std::printf("%zu\n", sv.substr(1, 2).size());
    std::string_view a = "abc";
    std::string_view b = "abd";
    std::printf("%d %d %d\n", (int)(a < b), (int)(a == std::string_view("abc")),
                (int)a.compare(b));
    // constexpr construction and comparison
    constexpr std::string_view cv = "abcdef";
    static_assert(cv.size() == 6, "constexpr size");
    static_assert(cv.substr(2, 3) == "cde", "constexpr substr");
    std::printf("%c %c\n", cv.front(), cv.back());
    // data() and size() for a view over a literal; empty view is not null-terminated
    std::string_view e;
    std::printf("%d %zu %d\n", (int)e.empty(), e.size(), (int)(e.find("x") == std::string_view::npos));
    // copy semantics: view into a std::string reflects mutation of the string
    std::string m = "xyz";
    std::string_view mv = m;
    m[0] = 'X';
    std::printf("%.*s\n", (int)mv.size(), mv.data());
    // find_first_of etc.
    std::printf("%zu\n", std::string_view("a-b-c").find_first_of("-"));
    return 0;
}
