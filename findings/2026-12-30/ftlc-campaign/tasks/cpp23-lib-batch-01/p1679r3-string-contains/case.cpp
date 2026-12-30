// P1679R3 basic_string/basic_string_view::contains
#include <string>
#include <string_view>
#include <cstdio>
int main() {
    std::string s = "hello world";
    std::string_view v = s;
    std::printf("%d %d %d %d %d\n", s.contains("world"), s.contains('w'), s.contains("xyz"),
                v.contains("lo w"), v.contains("xyz"));
    std::string e;
    std::printf("%d %d\n", e.contains(""), v.contains(std::string_view{}));
    std::wstring w = L"wide";
    std::printf("%d\n", w.contains(L"id"));
}
