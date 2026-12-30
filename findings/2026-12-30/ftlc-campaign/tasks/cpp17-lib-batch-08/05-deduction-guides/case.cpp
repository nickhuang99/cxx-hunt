#include <string>
#include <string_view>
#include <type_traits>
#include <iostream>
#include <vector>
int main() {
    std::string src = "iter";
    std::basic_string s1(src.begin(), src.end());
    static_assert(std::is_same<decltype(s1), std::basic_string<char>>::value, "guide 1");
    std::string_view sv = "viewed";
    std::basic_string s2(sv);
    static_assert(std::is_same<decltype(s2), std::basic_string<char>>::value, "guide 2");
    std::basic_string s3(sv, 1, 3);
    static_assert(std::is_same<decltype(s3), std::basic_string<char>>::value, "guide 3");
    std::wstring_view wsv = L"wide";
    std::basic_string s4(wsv, 0, 2);
    static_assert(std::is_same<decltype(s4), std::basic_string<wchar_t>>::value, "guide 3 wide");
    std::basic_string s5("literal");
    static_assert(std::is_same<decltype(s5), std::basic_string<char>>::value, "implicit guide");
    std::cout << s1 << "|" << s2 << "|" << s3 << "|" << s4.size() << "|" << s5 << "\n";
    std::vector<char16_t> v{u'h', u'i'};
    std::basic_string s6(v.begin(), v.end());
    static_assert(std::is_same<decltype(s6), std::basic_string<char16_t>>::value, "guide 1 u16");
    std::cout << s6.size() << "\n";
    return 0;
}
